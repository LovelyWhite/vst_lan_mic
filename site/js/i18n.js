'use strict';

// Language switch shared by index.html and config.html. Chinese is the source
// language; English comes from the dictionaries below. Default is Chinese and
// the choice is remembered in localStorage. Text nodes are translated in place
// so icons and markup keep working; elements that mix links/code with words use
// data-i18n-html and the EN_HTML table instead.
(() => {
  const KEY = 'lanmic.lang';

  const EN = {
    /* ---------------- index.html ---------------- */
    'LAN MIC：suxitech 出品的局域网音频桥，通过两个 VST3 插件实现 DAW 与手机之间的双向无线音频传输。':
      'LAN MIC: a LAN audio bridge by suxitech. Two VST3 plugins carry audio wirelessly in both directions between your DAW and your phone.',
    '快速开始': 'Quick start',
    '安装': 'Install',
    'LED 状态': 'LED status',
    '兼容性': 'Compatibility',
    'LAN MIC 设备 · Wi-Fi · VST3 · UAC2': 'LAN MIC device · Wi-Fi · VST3 · UAC2',
    '把机架里的效果': 'Rack effects,',
    '无线送到手机': 'wirelessly to your phone',
    'LAN MIC 把手机变成电脑 DAW 的外置 USB 耳麦： DAW 里的声音无线上送到手机麦克风，手机播放的声音无线回传到 DAW。 无需固定 IP，插上即用。':
      'LAN MIC turns your phone into an external USB mic/headset for the computer DAW: DAW audio is sent wirelessly to the phone microphone, and phone playback is sent back to the DAW. No fixed IP needed — plug in and go.',
    '打开网页驱动': 'Open web driver',
    '购买设备': 'Buy device',
    '上行 · DAW → 手机麦克风': 'Uplink · DAW → phone mic',
    '下行 · 手机播放 → DAW': 'Downlink · phone playback → DAW',
    '宿主输出 · Studio One 等': 'Host output · Studio One etc.',
    'VST3 插件 · 编码上送': 'VST3 plugin · encodes uplink',
    '48 kHz · Opus 20 ms 帧': '48 kHz · 20 ms Opus frames',
    'LAN MIC 设备': 'LAN MIC device',
    '网络增益': 'Network gain',
    'UAC2 麦克风 · 注入手机输入': 'UAC2 microphone · feeds phone input',
    '手机麦克风': 'Phone microphone',
    '系统输入 · Android / iPhone': 'System input · Android / iPhone',
    '手机播放': 'Phone playback',
    '系统输出 · 直播 / 录音 / 播放器': 'System output · streaming / recording / player',
    'UAC2 扬声器 · 接收手机播放': 'UAC2 speaker · receives phone playback',
    'VST3 插件 · 解码回传': 'VST3 plugin · decodes return',
    '宿主输入 · 跟随工程采样率': 'Host input · follows project sample rate',
    'LAN MIC 设备：透明外壳的 USB-C 发射器，可见 PCB、屏蔽罩与主控':
      'LAN MIC device: transparent USB-C dongle with the PCB, shield can and main chip visible',
    'LAN MIC Send 插件界面': 'LAN MIC Send plugin UI',
    'LAN MIC Return 插件界面': 'LAN MIC Return plugin UI',
    '特性': 'Features',
    '为稳定传输而生': 'Built for stable transmission',
    '从发现设备到音频流水线，每个环节都为「不卡顿」做了针对性设计。':
      'From device discovery to the audio pipeline, every stage is designed to stay glitch-free.',
    '零配置发现': 'Zero-config discovery',
    '局域网广播自动发现 LAN MIC 设备，无需固定 IP 或手动填写地址；多网卡环境下逐接口绑定，规避 VPN 与虚拟网卡干扰。':
      'LAN MIC devices are discovered by LAN broadcast — no fixed IP or manual address entry; on multi-NIC machines each interface is bound separately to dodge VPN and virtual adapters.',
    '采样率自适应': 'Adaptive sample rate',
    '网络与 USB 固定 48 kHz，插件自动转换 DAW 工程采样率，44.1 / 48 / 88.2 / 96 kHz 工程即插即用。':
      'Network and USB stay at 48 kHz while the plugins convert the project rate, so 44.1 / 48 / 88.2 / 96 kHz projects just work.',
    '双向真立体声': 'True stereo both ways',
    '上下行都保留左右声道分离，Opus 192 kbps 立体声编码；两个方向丢包均由解码器智能补帧掩盖。':
      'Both directions keep the left/right channels separate with Opus 192 kbps stereo; packet loss in either direction is concealed by the decoder.',
    '无锁实时流水线': 'Lock-free realtime pipeline',
    '独立网络线程 + 原子同步有界队列，电脑端无锁；短丢包平滑补偿、欠载淡出、延迟积累自动裁剪。':
      'A dedicated network thread with atomic bounded queues keeps the computer side lock-free; short losses are smoothed, underruns fade out and latency creep is trimmed automatically.',
    '智能省电': 'Smart power saving',
    '设备在 USB 音频空闲时自动休眠省电，音频流恢复瞬间唤醒，待机不影响使用。':
      'The device sleeps when USB audio is idle and wakes instantly when the stream returns — standby never gets in the way.',
    '一物两用，全平台兼容': 'One device, every platform',
    '标准 UAC2 USB 音频：插手机即无线麦克风与监听耳麦，插电脑、平板也能直接作为外置声卡使用，Windows / macOS / Android / iOS 全平台即插即用。':
      'Standard UAC2 USB audio: plug into a phone for a wireless mic and headset, or into a computer or tablet as an external sound card — plug and play on Windows / macOS / Android / iOS.',
    '插件': 'Plugins',
    '两个插件，两条链路': 'Two plugins, two paths',
    '深色界面与 DAW 融为一体。设备、增益、启停与连接统计一目了然。':
      'The dark UI blends into your DAW. Device, gain, on/off and connection stats at a glance.',
    '插入要送给手机的音轨或总线。始终保留本地原声，':
      'Insert it on the track or bus you want to send to the phone. Local sound is always kept; ',
    '只调整发送到手机的音量，旁路不影响监听。':
      'only changes the volume sent to the phone; bypass does not affect monitoring.',
    '插入独立监听音轨，用手机回传声音': 'Insert it on a dedicated monitor track to',
    '替换': 'replace',
    '输入。无需先打开编辑器，工程加载即自动启动接收租约。':
      ' its input with the sound returned from the phone. No need to open the editor first — the receive lease starts when the project loads.',
    '四步跑通全链路': 'The full chain in four steps',
    '连接硬件 → 设备配网 → 安装插件 → DAW 路由。全程约 10 分钟。':
      'Connect hardware → provision the device → install the plugins → route in the DAW. About 10 minutes in total.',
    '连接硬件与网络': 'Connect hardware and network',
    '设备自带 Type-C 公头，': 'The device has a built-in USB-C plug — ',
    '直接插入手机': 'plug it straight into the phone',
    '即可；供电不足时使用有源 USB Hub。': '; use a powered USB hub if power is short.',
    '设备与电脑接入': 'The device and computer must join ',
    '同一局域网': 'the same LAN',
    '；设备使用 2.4 GHz Wi-Fi，请关闭路由器 AP 客户端隔离。':
      '; the device uses 2.4 GHz Wi-Fi, so turn off AP client isolation on the router.',
    '在手机上选择 LAN MIC 设备作为外置 USB 麦克风/耳麦。':
      'On the phone, select the LAN MIC device as the external USB microphone/headset.',
    '为设备配网': 'Provision the device',
    '选择 2.4 GHz Wi-Fi 并输入密码，凭据保存在设备中，之后开机自动连接。':
      'Choose a 2.4 GHz Wi-Fi network and enter its password; the device stores the credentials and reconnects automatically on boot.',
    '需要更换网络时，': 'To change networks, ',
    '长按设备按键约 3 秒': 'hold the device button for about 3 seconds',
    '清除凭据，重新进入配网。': ' to erase the credentials and re-enter provisioning.',
    '安装插件': 'Install the plugins',
    'DAW 路由与验证': 'Route and verify in the DAW',
    '在要发给手机的音轨/总线上插入': 'Insert',
    '。': '.',
    '在独立、启用监听且持续处理的音轨/总线上插入': 'Put',
    '两个插件选择': 'Select ',
    '同一台设备': 'the same device',
    '；多设备环境请显式指定。': ' in both plugins; with multiple devices, pick it explicitly.',
    '在目标手机 App 中授权使用外置 USB 麦克风/耳麦。':
      'Grant the target phone app access to the external USB microphone/headset.',
    '插件状态栏显示': 'The plugin status bar shows',
    '即链路就绪。': 'when the link is ready.',
    '不要把 Return 的返回总线再送进 Send，避免环回啸叫。':
      'Do not route the Return bus back into Send — that causes loop howling.',
    '延迟提示：': 'Latency note: ',
    '初始配置偏向稳定，适合直播推流、录音与监听场景，不建议替代要求极低延迟的有线现场监听。实际端到端延迟需按环境实测。':
      'The defaults favour stability for streaming, recording and monitoring; they are no substitute for wired live monitoring that needs very low latency. Measure end-to-end latency in your own environment.',
    '下载与安装': 'Download & install',
    '提供 macOS / Windows 图形化安装包，双击即可完成安装。':
      'Graphical installers for macOS and Windows — double-click to install.',
    '双击 pkg 安装包，向导式安装到系统 VST3 插件目录':
      'Double-click the pkg and follow the wizard into the system VST3 folder',
    '支持 Intel 与 Apple Silicon': 'Supports Intel and Apple Silicon',
    '双击 exe 安装器，可选「为所有人 / 仅为我」安装':
      'Double-click the exe; install for all users or just you',
    '到系统 VST3 插件目录': 'into the system VST3 folder',
    '下载 macOS 版': 'Download for macOS',
    '下载 Windows 版': 'Download for Windows',
    '购买设备：': 'Buy the device: ',
    'VST3 插件随 LAN MIC 设备免费提供，': 'The VST3 plugins come free with the LAN MIC device, ',
    '前往闲鱼购买': 'buy on Xianyu',
    '首次使用：': 'First use: ',
    '安装完成后启动 DAW 并重新扫描插件；若之前有旧版本插件，请先删除插件目录中的旧 bundle 再扫描。':
      'After installing, start the DAW and rescan plugins; if an older version was installed, delete its bundle from the plugin folder first.',
    '小灯怎么看': 'How to read the LED',
    '设备出状况别慌，看一眼小灯就知道它在干嘛。':
      'If the device acts up, one glance at the LED tells you what it is doing.',
    '灯怎么闪': 'LED pattern',
    '它在干嘛': 'What it means',
    '快闪，一秒 4 下': 'Fast blink, 4× per second',
    '正在连 Wi-Fi，稍等几秒就好': 'Connecting to Wi-Fi — give it a few seconds.',
    '慢闪，一秒 1 下': 'Slow blink, 1× per second',
    '在等你配网：手机连上它的热点「LAN MIC」，给它选好 Wi-Fi 就行':
      'Waiting for setup: join its “LAN MIC” hotspot on your phone and pick a Wi-Fi network.',
    '快闪，一秒 2 下半': 'Fast blink, 2× per second',
    '正在自动升级固件：别断电，升完会自动重启恢复':
      'Updating firmware automatically — do not power off; it reboots when done.',
    '一直亮': 'Solid',
    'Wi-Fi 连好了，随时可以开始用': 'Wi-Fi connected — ready when you are.',
    '一秒短闪 1 下': 'One short flash per second',
    '正在传声音，一切正常': 'Audio is streaming — all normal.',
    '急闪，一秒 7 下': 'Rapid blink, 7× per second',
    '你长按了按键 3 秒：松开就会忘记 Wi-Fi，重新配网':
      'You held the button for 3 seconds — release to forget Wi-Fi and re-provision.',
    '一秒连闪 2 下': 'Two flashes per second',
    '设备启动出错了，拔下来重新插一次': 'Boot error — unplug and plug it in again.',
    '兼容性与注意事项': 'Compatibility and notes',
    '开播之前，花一分钟确认这些边界条件。':
      'Before going live, take a minute to check these boundaries.',
    '全平台兼容': 'Works on every platform',
    '设备是一枚标准 UAC2 USB 声卡。插进手机就是无线麦克风与耳麦：Android 直接插 USB-C，iPhone 的 USB-C 口同样直插，Lightning 口需接相机转接器。插进 Windows / macOS / Linux 电脑，则直接作为外置声卡使用。':
      'The device is a standard UAC2 USB sound card. Plugged into a phone it becomes a wireless microphone and headset: Android takes USB-C directly, iPhone USB-C works the same, and Lightning needs the camera adapter. Plugged into a Windows / macOS / Linux computer it works as an external sound card.',
    '应用采纳': 'App support',
    '系统枚举成功不代表所有通话/直播 App 都会采用该输入，部分应用可能强制使用内置麦克风或单声道。':
      'Being enumerated by the system does not guarantee every call or streaming app will use this input; some apps force the built-in mic or mono.',
    '网络安全': 'Network security',
    '仅限可信局域网使用，不要映射端口到公网。':
      'Use only on trusted LANs; never expose the ports to the internet.',
    '网络环境': 'Network environment',
    '关闭 AP 客户端隔离；VPN、多网卡、访客网络可能影响设备发现。':
      'Turn off AP client isolation; VPNs, multiple NICs and guest networks can interfere with discovery.',
    'DAW 导出': 'DAW export',
    '离线导出时网络音频自动禁用；需要导出手机声音请先实时录制成音频文件。':
      'Network audio is disabled during offline export; to capture phone sound, record it in realtime first.',

    /* ---------------- config.html ---------------- */
    '网页驱动 · LAN MIC': 'Web driver · LAN MIC',
    '网页驱动': 'Web driver',
    'LAN MIC 网页驱动：浏览器直连设备，查看状态、改名、调通道与固件维护，无需安装驱动。':
      'LAN MIC web driver: talk to the device straight from your browser to check status, rename it, switch channels and maintain firmware — no driver needed.',
    '未连接': 'Not connected',
    '已连接': 'Connected',
    '刷新设备信息': 'Refresh device info',
    '连接设备': 'Connect device',
    '断开': 'Disconnect',
    '← 返回产品页': '← Back to product page',
    '当前浏览器不支持 Web Serial 与 WebUSB（如 iOS Safari、Firefox），本页无法与设备通信，请使用 Chrome 或 Edge 打开。':
      'This browser does not support Web Serial or WebUSB (e.g. iOS Safari, Firefox), so this page cannot talk to the device. Open it in Chrome or Edge.',
    '还没有连接设备': 'No device connected',
    '列表里没有设备？拔下来重新插入一次，并使用 Chrome 或 Edge。':
      'No device in the list? Unplug it, plug it back in, and use Chrome or Edge.',
    '设备状态': 'Device status',
    '设备名称': 'Device name',
    '例如 Studio-Mic': 'e.g. Studio-Mic',
    '保存': 'Save',
    '音频通道': 'Audio routing',
    '接收 DAW 输入': 'Receive DAW input',
    '开启后设备将接收 DAW 音频送入手机麦克风':
      'When on, the device feeds DAW audio into the phone microphone',
    '转接设备音频': 'Route device audio',
    '开启后设备将转接手机音频到 DAW': 'When on, the device routes phone audio back to the DAW',
    '打开或关闭即自动保存，修改需重启设备生效':
      'Changes save automatically and take effect after a reboot',
    '播放缓冲': 'Playback buffer',
    'DAW 到手机方向的缓冲目标（20–520 毫秒）。调低延迟更小但更怕网络抖动，调高更稳；松开即自动保存，立即生效并记住':
      'Buffer target for the DAW-to-phone path (20–520 ms). Lower means less latency but more jitter sensitivity; higher is steadier. Saved on release, applied immediately.',
    '维护': 'Maintenance',
    '清除 WiFi 凭据': 'Erase Wi-Fi credentials',
    '重启设备': 'Reboot device',
    '只清除设备保存的 WiFi 名称和密码，设备名称与音频通道不受影响；重启后设备重新进入配网。设备连不上时用下方「更新设备固件」恢复':
      'Only erases the saved Wi-Fi name and password; device name and audio routing are kept. After rebooting the device re-enters provisioning. If it cannot connect, recover it with “Update device firmware” below.',
    '更新设备固件': 'Update device firmware',
    '连接设备后自动检查版本是否有新固件':
      'Checks for new firmware after the device connects',
    '把设备从电脑上拔下来': 'Unplug the device from the computer',
    '按住设备上的按钮不放': 'Hold the button on the device',
    '保持按住，把设备重新插入电脑': 'Keep holding it and plug the device back in',
    '点下方「开始更新」，在端口列表里选': 'Click “Start update” below and pick',
    '开始更新': 'Start update',
    '更新会覆盖设备上的程序；网页驱动连不上或固件损坏时也可按上面步骤更新':
      'The update overwrites the device firmware; use the steps above whenever the web driver cannot connect or the firmware is corrupted',
    '获取设备信息': 'Fetch device info',
    '保存中': 'Saving',
    '清除中': 'Erasing',
    '重启中': 'Rebooting',
    '操作': 'Operation',
    '失败：': ' failed: ',
    '内容过长，请缩短后重试': 'Input too long — shorten it and retry',
    '设备无响应，请确认设备已插入本机 USB 口':
      'Device not responding — check it is plugged into this computer',
    '发送失败，请重新连接设备': 'Send failed — reconnect the device',
    '设备信息已更新': 'Device info updated',
    '设备名称已保存，插件端立即生效，热点名称点击「重启设备」后生效':
      'Device name saved; the plugins see it immediately, the hotspot name changes after “Reboot device”',
    '当前设备名称：{v}': 'Current device name: {v}',
    '已开启': ' on',
    '已关闭': ' off',
    '，重启后生效': ', effective after reboot',
    '播放缓冲已设为 {v} ms，立即生效': 'Playback buffer set to {v} ms — effective immediately',
    '已清除 WiFi 凭据，点击「重启设备」后设备重新进入配网':
      'Wi-Fi credentials erased; the device re-enters provisioning after clicking “Reboot device”',
    '设备正在重启，稍后请重新连接': 'The device is rebooting — reconnect in a moment',
    '已连接，正在获取设备信息…': 'Connected — fetching device info…',
    '当前浏览器不支持 Web Serial 与 WebUSB，无法与设备通信，请使用 Chrome 或 Edge':
      'This browser does not support Web Serial or WebUSB, so it cannot talk to the device; use Chrome or Edge',
    '连接失败：': 'Connection failed: ',
    '请重新插入设备后再试一次': 'plug the device back in and try again',
    '设备名称请填 1–32 字节（中文按 3 字节计），不能为空或只含空格，不要包含 |':
      'Device name must be 1–32 bytes (each CJK character counts as 3), must not be empty or only spaces, and must not contain |',
    '正在获取设备状态，请稍候': 'Fetching device state — one moment',
    '清除后当前网络连接会立即断开，设备名称与音频通道不受影响。确定清除设备保存的 WiFi 名称和密码？':
      'The current network connection drops immediately; device name and audio routing are kept. Erase the saved Wi-Fi name and password?',
    '立即重启设备？': 'Reboot the device now?',
    '当前浏览器无法更新固件：请使用 Android/PC/MacOS Chrome 或 Edge':
      'This browser cannot update firmware: use Chrome or Edge on Android/PC/macOS',
    '无法读取 firmware/manifest.json': 'Cannot read firmware/manifest.json',
    '连接设备…': 'Connecting…',
    '下载固件…': 'Downloading firmware…',
    '写入 {p} · {n}%': 'Writing {p} · {n}%',
    '下载 {p} 失败（HTTP {s}）': 'Failed to download {p} (HTTP {s})',
    '固件更新完成': 'Firmware update complete',
    '固件更新失败：': 'Firmware update failed: ',
    '发现新版本 {v}（设备当前 {d}），可按下方步骤更新':
      'Version {v} available (device has {d}); update with the steps below',
    '当前已是最新版本 {v}': 'Already up to date ({v})',
    '设备标识': 'Device ID',
    '序列号': 'Serial number',
    '会话编号': 'Session ID',
    '版本号': 'Version',
    '已运行': 'Uptime',
    '本机 IP': 'Local IP',
    '信号强度': 'Signal',
    '已连网络': 'Connected network',
    '网关': 'Gateway',
    '设备': 'Device',
    '运行': 'Runtime',
    '网络': 'Network',
  };

  // Containers where Chinese words wrap links/code and word order cannot be
  // swapped fragment by fragment.
  const EN_HTML = {
    'step2-hotspot':
      'On first use the device creates an open hotspot <code>LAN MIC-&lt;device ID&gt;</code>; the provisioning page opens by itself once the phone connects (or visit <code>http://192.168.4.1</code>).',
    'step3-install':
      'Use the <a href="#install">installer below</a>, double-click through the wizard to install into your DAW\'s plugin folder, then rescan plugins in the DAW to see <code>LAN MIC Send</code> and <code>LAN MIC Return</code>.',
    'idle-main':
      'Plug LAN MIC into the computer\'s USB port, click “Connect device” at the top right, and pick <code>LAN MIC</code> in the browser popup.',
  };

  const norm = (s) => s.replace(/\s+/g, ' ').trim();
  // Reverse map so switching back to Chinese restores the source wording.
  const ZH = {};
  for (const k in EN) ZH[norm(EN[k])] = k;

  // Guard the reverse map: two Chinese keys sharing one English value would
  // restore the wrong wording.
  (() => {
    const seen = new Map();
    for (const k in EN) {
      const v = norm(EN[k]);
      if (seen.has(v)) console.error('i18n duplicate translation:', v, 'for', k, 'and', seen.get(v));
      seen.set(v, k);
    }
  })();

  const getLang = () => {
    try {
      return localStorage.getItem(KEY) === 'en' ? 'en' : 'zh';
    } catch {
      return 'zh';
    }
  };
  let lang = getLang();

  const lookup = () => (lang === 'en' ? EN : ZH) || {};

  // Text nodes keep their surrounding whitespace; only the core is swapped.
  function swap(s) {
    const lead = /^\s*/.exec(s)[0];
    const trail = /\s*$/.exec(s)[0];
    const core = s.slice(lead.length, s.length - trail.length);
    if (!core) return s;
    const hit = lookup()[norm(core)];
    return hit ? lead + hit + trail : s;
  }

  function swapWhole(s) {
    return lookup()[norm(s)] || s;
  }

  function t(text, vars) {
    let out = swapWhole(text);
    if (vars) for (const k in vars) out = out.split('{' + k + '}').join(vars[k]);
    return out;
  }

  const zhHtml = new WeakMap();

  function applyHtml() {
    for (const el of document.querySelectorAll('[data-i18n-html]')) {
      if (!zhHtml.has(el)) zhHtml.set(el, el.innerHTML);
      const en = EN_HTML[el.dataset.i18nHtml];
      if (en) el.innerHTML = lang === 'en' ? en : zhHtml.get(el);
    }
  }

  function applyText() {
    const root = document.body;
    if (!root) return;
    const walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT, {
      acceptNode(node) {
        const parent = node.parentNode;
        if (!parent || /^(SCRIPT|STYLE)$/.test(parent.nodeName)) return NodeFilter.FILTER_REJECT;
        if (parent.closest && parent.closest('[data-i18n-html]')) return NodeFilter.FILTER_REJECT;
        return NodeFilter.FILTER_ACCEPT;
      },
    });
    const nodes = [];
    while (walker.nextNode()) nodes.push(walker.currentNode);
    for (const node of nodes) node.nodeValue = swap(node.nodeValue);
  }

  const ATTRS = ['title', 'placeholder', 'aria-label', 'alt'];

  function applyAttrs() {
    for (const el of document.querySelectorAll('[title],[placeholder],[aria-label],[alt]')) {
      if (el.closest && el.closest('[data-i18n-html]')) continue;
      for (const name of ATTRS) {
        const v = el.getAttribute(name);
        if (!v) continue;
        const hit = swapWhole(v);
        if (hit !== v) el.setAttribute(name, hit);
      }
    }
  }

  function applyHead() {
    const title = document.querySelector('title');
    if (title) title.textContent = swapWhole(title.textContent);
    const meta = document.querySelector('meta[name="description"]');
    const desc = meta && meta.getAttribute('content');
    if (desc) meta.setAttribute('content', swapWhole(desc));
  }

  function apply() {
    lang = getLang();
    applyHtml();
    applyText();
    applyAttrs();
    applyHead();
    document.documentElement.lang = lang === 'en' ? 'en' : 'zh-CN';
    for (const btn of document.querySelectorAll('[data-lang-toggle]')) {
      btn.textContent = lang === 'en' ? '中文' : 'EN';
      btn.setAttribute('aria-label', lang === 'en' ? 'Switch to Chinese' : 'Switch to English');
    }
  }

  // Pages with runtime messages (config.html) re-render them here.
  let onChange = null;

  function setLang(next) {
    try { localStorage.setItem(KEY, next === 'en' ? 'en' : 'zh'); } catch { /* storage blocked */ }
    apply();
    if (onChange) onChange(lang);
  }

  document.addEventListener('click', (e) => {
    const btn = e.target.closest && e.target.closest('[data-lang-toggle]');
    if (!btn) return;
    e.preventDefault();
    setLang(getLang() === 'en' ? 'zh' : 'en');
  });

  window.LMIC_I18N = {
    getLang,
    t,
    apply,
    setLang,
    set onChange(fn) { onChange = fn; },
  };

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', apply);
  } else {
    apply();
  }
})();
