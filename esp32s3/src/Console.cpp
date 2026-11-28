#include "Console.h"

#include <WiFi.h>
#include <Preferences.h>
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <strings.h>

#include "AudioTasks.h"
#include "DeviceIdentity.h"
#include "Protocol.h"
#include "Serial.h"
#include "Version.h"

namespace lanmic {

char deviceName[33]{};
bool enableEpIn = true, enableEpOut = true;
uint32_t playoutTargetMs = sos::StereoPlayout::targetMs;

namespace {

constexpr char kNvsNamespace[] = "lanmic";
// shortcut: the key name is legacy (it stored the provisioning SSID before the
// field became the device display name); renaming it would lose saved values.
constexpr char kKeyName[] = "prov_ssid";
constexpr char kKeyEpIn[] = "ep_in";
constexpr char kKeyEpOut[] = "ep_out";
constexpr char kKeyBufMs[] = "buf_ms";
constexpr size_t kLineMax = 64;

bool parseSwitch(const char* text, bool& value) {
    if (!text || !*text) return false;
    if (!strcasecmp(text, "0") || !strcasecmp(text, "off") ||
        !strcasecmp(text, "false")) {
        value = false;
        return true;
    }
    if (!strcasecmp(text, "1") || !strcasecmp(text, "on") ||
        !strcasecmp(text, "true")) {
        value = true;
        return true;
    }
    return false;
}

// Whole milliseconds within the playout's capacity; surrounding spaces are ok.
bool parseBufMs(const char* text, uint32_t& value) {
    if (!text || !*text) return false;
    char* end = nullptr;
    const long ms = strtol(text, &end, 10);
    while (*end == ' ') ++end;
    if (end == text || *end || ms < long(sos::kOpusFrameDurationMs) ||
        ms > long(sos::StereoPlayout::maxTargetMs)) return false;
    value = uint32_t(ms);
    return true;
}

// Field bodies: the | separator and backslash are backslash-escaped,
// everything else (UTF-8 included) passes through. dst needs 3 bytes.
// shortcut: console input is printable ASCII, so control bytes only ever
// arrive from an over-the-air Wi-Fi SSID; revisit if parsing must be strict.
size_t pipeEscapeChar(char* dst, unsigned char c) {
    if (c == '|' || c == '\\') {
        dst[0] = '\\';
        dst[1] = char(c);
        return 2;
    }
    dst[0] = char(c);
    return 1;
}

// One pipe-delimited line per reply: "OK|cmd|f1|f2", "OKR|..." (needs a
// reboot) or "ERR|cmd|reason". Fields are positional with a fixed order per
// command, so the key names can go and the lines stay short; scripts tell
// replies apart from the [D] diagnostics that the other tasks keep printing
// by the OK/OKR/ERR prefix. Field order is documented in README.
struct Reply {
    Print& out;

    Reply(Print& o, const char* kind, const char* cmd) : out(o) {
        out.print(kind);
        field(cmd);
    }
    void field(const char* value) {
        char esc[3];
        out.print('|');
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(value);
             *p; ++p) {
            out.write(reinterpret_cast<const uint8_t*>(esc), pipeEscapeChar(esc, *p));
        }
    }
    void num(long long value) {
        out.print('|');
        out.printf("%lld", value);
    }
    void boolean(bool value) {
        out.print(value ? "|1" : "|0");
    }
    void close() {
        out.println();
    }
};

// shortcut: the grammar is static, so the command list is spelled out as
// text; build it with Reply if the commands ever become data.
void printHelp(Print& out) {
    Reply r{out, "OK", "help"};
    r.field("help,info,name,epin,epout,buf,erase,reboot");
    r.close();
}

void printInfo(Print& out, const char* cmd) {
    const bool connected = WiFi.status() == WL_CONNECTED;
    Reply r{out, "OK", cmd};
    r.field(identity);
    r.field(usbSerial);
    r.num(bootSession);
    r.field(LANMIC_FW_VERSION); // firmware version; sos::kVersion stays the wire protocol id
    r.num(millis());
    if (connected) {
        r.field(WiFi.localIP().toString().c_str());
        r.num(WiFi.RSSI());
        r.field(WiFi.SSID().c_str());
        r.field(WiFi.gatewayIP().toString().c_str());
    } else { // empty fields keep the positional layout stable
        r.field("");
        r.field("");
        r.field("");
        r.field("");
    }
    r.field(deviceName);
    r.boolean(enableEpIn);
    r.boolean(enableEpOut);
    r.num(playoutTargetMs);
    r.close();
}

void replyError(Print& out, const char* cmd, const char* reason) {
    Reply r{out, "ERR", cmd};
    r.field(reason);
    r.close();
}

void handleLine(Print& out, char* line, Preferences& prefs) {
    while (*line == ' ') ++line;
    char* argument = strchr(line, ' ');
    if (argument) *argument++ = '\0';

    if (!*line) {
        return;
    } else if (!strcasecmp(line, "help")) {
        printHelp(out);
    } else if (!strcasecmp(line, "info")) {
        printInfo(out, line);
    } else if (!strcasecmp(line, "name")) {
        if (!argument || !*argument) {
            Reply r{out, "OK", line};
            r.field(deviceName);
            r.close();
            return;
        }
        size_t length = strlen(argument);
        while (length && argument[length - 1] == ' ') argument[--length] = '\0';
        // '|' is the unescaped field separator of the UDP Offer payload.
        if (length == 0 || length >= sizeof(deviceName) || strchr(argument, '|')) {
            replyError(out, line, "name needs 1-32 bytes, no |");
            return;
        }
        if (!prefs.putString(kKeyName, argument)) {
            replyError(out, line, "NVS write failed");
            return;
        }
        snprintf(deviceName, sizeof(deviceName), "%s", argument);
        Reply r{out, "OKR", line};
        r.field(deviceName);
        r.close();
    } else if (!strcasecmp(line, "epin") || !strcasecmp(line, "epout")) {
        const bool isInput = strcasecmp(line, "epin") == 0;
        bool value = false;
        if (!parseSwitch(argument, value)) {
            Reply r{out, "OK", line};
            r.boolean(isInput ? enableEpIn : enableEpOut);
            r.close();
            return;
        }
        if (!prefs.putBool(isInput ? kKeyEpIn : kKeyEpOut, value)) {
            replyError(out, line, "NVS write failed");
            return;
        }
        if (isInput) enableEpIn = value; else enableEpOut = value;
        Reply r{out, "OK", line};
        r.boolean(value);
        r.close();
        out.flush(); // the reply must reach the host before the detach below
    } else if (!strcasecmp(line, "buf")) {
        uint32_t ms = 0;
        if (!argument || !*argument) {
            Reply r{out, "OK", line};
            r.num(playoutTargetMs);
            r.close();
            return;
        }
        if (!parseBufMs(argument, ms)) {
            char reason[48];
            snprintf(reason, sizeof(reason), "buf needs %u-%u ms",
                     unsigned(sos::kOpusFrameDurationMs),
                     unsigned(sos::StereoPlayout::maxTargetMs));
            replyError(out, line, reason);
            return;
        }
        if (!prefs.putUInt(kKeyBufMs, ms)) {
            replyError(out, line, "NVS write failed");
            return;
        }
        playoutTargetMs = ms;
        // Atomic store only; the audio consumer applies it on its next pass.
        audioQueues->microphone.setTargetMs(ms);
        Reply r{out, "OK", line};
        r.num(ms);
        r.close();
    } else if (!strcasecmp(line, "erase")) {
        // Saved Wi-Fi credentials only; the device name and the USB
        // endpoint switches keep their NVS values. Like the BOOT-button reset in
        // loop(), but there is no immediate reboot here, so the in-RAM STA config
        // must go too: a later reconnect would store it back into NVS.
        WiFi.setAutoReconnect(false);
        // eraseAP() and the config-zeroing disconnect both need the STA driver
        // up, and the provisioning portal runs AP-only (WiFiManager stops STA),
        // so bring STA up without connecting.
        WiFi.STA.begin(false);
        // Not gated on: disconnect() fails when the AP is slower than its 1 s
        // wait, and eraseAP() == esp_wifi_restore() resets the config anyway.
        WiFi.disconnect(false, true, 1000);
        WiFi.eraseAP();
        Reply r{out, "OKR", line};
        r.close();
    } else if (!strcasecmp(line, "reboot")) {
        Reply r{out, "OK", line};
        r.close();
        out.flush();
        delay(50);
        ESP.restart();
    } else {
        replyError(out, line, "unknown command");
    }
}

struct LineInput {
    Stream& in;
    Print& out;
    Preferences& prefs;
    char buf[kLineMax]{};
    size_t len = 0;
    bool dropping = false;

    void poll() {
        int c;
        // No delay in this loop: in.read() is a zero-timeout queue pop, so the
        // loop exits by itself on an empty queue and never spins. Draining as fast
        // as possible is required, not an optimisation — a full 256-byte rx_queue
        // makes USBCDC::_onRX() block in xQueueSend for 100 ms per byte, and that
        // runs on the "usbd" task, which is also the only thing that feeds the
        // audio ISO IN transfers. Blocking it stalls the microphone stream.
        while ((c = in.read()) >= 0) {
            if (c == '\n' || c == '\r') {
                buf[len] = '\0';
                if (len) handleLine(out, buf, prefs);
                len = 0;
                dropping = false;
            } else if (!dropping && ((c >= ' ' && c <= '~') || c >= 0x80)) {
                // UTF-8 bytes (>= 0x80) pass through so names can hold CJK;
                // control bytes are still dropped as noise.
                if (len + 1 < kLineMax) buf[len++] = char(c);
                else dropping = true;
            }
        }
    }
};

// shortcut: assert-based self-check for the parser and the field encoder; move
// to a host test if the command grammar grows.
void selfCheck() {
    bool value = false;
    assert(parseSwitch("0", value) && !value);
    assert(parseSwitch("on", value) && value);
    assert(parseSwitch("TRUE", value) && value);
    assert(!parseSwitch("2", value));
    assert(!parseSwitch("", value));
    assert(!parseSwitch(nullptr, value));
    uint32_t ms = 0;
    assert(parseBufMs("80", ms) && ms == 80);
    assert(parseBufMs(" 100 ", ms) && ms == 100);
    assert(!parseBufMs("19", ms));
    assert(!parseBufMs("abc", ms));
    assert(!parseBufMs("80x", ms));
    assert(!parseBufMs("", ms));
    assert(!parseBufMs(nullptr, ms));
    char edge[16];
    snprintf(edge, sizeof(edge), "%u", unsigned(sos::StereoPlayout::maxTargetMs));
    assert(parseBufMs(edge, ms) && ms == sos::StereoPlayout::maxTargetMs);
    snprintf(edge, sizeof(edge), "%u", unsigned(sos::StereoPlayout::maxTargetMs + 1));
    assert(!parseBufMs(edge, ms));
    char esc[4];
    assert(pipeEscapeChar(esc, '|') == 2 && memcmp(esc, "\\|", 2) == 0);
    assert(pipeEscapeChar(esc, '\\') == 2 && memcmp(esc, "\\\\", 2) == 0);
    assert(pipeEscapeChar(esc, 'a') == 1 && esc[0] == 'a');
    assert(pipeEscapeChar(esc, 0xC3) == 1 && esc[0] == char(0xC3));
}

} // namespace

void loadDeviceConfig() {
    deviceName[0] = '\0';
    enableEpIn = enableEpOut = true;
    playoutTargetMs = sos::StereoPlayout::targetMs;
    Preferences prefs;
    if (prefs.begin(kNvsNamespace, true)) {
        prefs.getString(kKeyName, deviceName, sizeof(deviceName));
        enableEpIn = prefs.getBool(kKeyEpIn, true);
        enableEpOut = prefs.getBool(kKeyEpOut, true);
        playoutTargetMs = prefs.getUInt(kKeyBufMs, sos::StereoPlayout::targetMs);
        prefs.end();
    }
    // A stale NVS value must not exceed what the queue can hold.
    playoutTargetMs = std::max(sos::kOpusFrameDurationMs,
        std::min(sos::StereoPlayout::maxTargetMs, playoutTargetMs));
    audioQueues->microphone.setTargetMs(playoutTargetMs);
    if (!deviceName[0]) {
        snprintf(deviceName, sizeof(deviceName), "%s", identity);
    }
}

void consoleTask(void*) {
    selfCheck();
    Preferences prefs;
    if (!prefs.begin(kNvsNamespace)) {
        SERIAL_PRINTF("[D] Console NVS open failed; settings are read-only\n");
    }
    // Replies go through cdcSerial so a host that stops draining CDC IN
    // (audio playback) cannot trap this task in USBCDC::write()'s spin loop.
    LineInput usbInput{USBSerial, cdcSerial, prefs};
    for (;;) {
        usbInput.poll();
        // Must stay far shorter than the time it takes to fill the 256-byte
        // rx_queue, or _onRX() blocks the "usbd" task and stalls audio ISO IN
        // (see poll()). 50 ms also caps command latency at 50 ms; polling an
        // empty queue is a zero-timeout pop, so the cost is negligible.
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

} // namespace lanmic
