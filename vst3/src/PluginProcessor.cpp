#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace {
// juce::String(const char*) decodes as ASCII and mangles bytes above 127, so
// the Chinese literals must be passed as UTF-8 explicitly.
juce::String utf8(const char* text) { return juce::String::fromUTF8(text); }
} // namespace

juce::AudioProcessorValueTreeState::ParameterLayout BridgeProcessor::makeParameters() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID{"enabled", 1}, "Network enabled", true));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"gain", 1}, "Network gain (dB)",
        juce::NormalisableRange<float>{-60.0f, 12.0f, 0.1f}, 0.0f));
    if constexpr (!sending)
        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"bufferMs", 1}, "Buffer target (ms)",
            juce::NormalisableRange<float>{float(sos::kOpusFrameDurationMs),
                                           float(sos::StereoPlayout::maxTargetMs),
                                           float(sos::kOpusFrameDurationMs)},
            float(sos::StereoPlayout::targetMs)));
    return layout;
}

BridgeProcessor::BridgeProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "LAN MIC", makeParameters()) {
    gainParam_ = parameters.getRawParameterValue("gain");
    enabledParam_ = parameters.getRawParameterValue("enabled");
    if constexpr (!sending) bufferMsParam_ = parameters.getRawParameterValue("bufferMs");
    parameters.addParameterListener("enabled", this);
}

BridgeProcessor::~BridgeProcessor() {
    parameters.removeParameterListener("enabled", this);
    network.setEnabled(false);
}

void BridgeProcessor::parameterChanged(const juce::String&, float value) {
    if constexpr (sending) {
        // Also release the lease when the DAW has stopped calling processBlock().
        if (value < 0.5f) network.setEnabled(false);
    } else {
        // Receiver control-plane activity must not depend on the editor or on
        // the host feeding an input-silent effect into processBlock().
        network.setEnabled(value >= 0.5f && !offline_.load());
    }
}

void BridgeProcessor::resetSendResampler() {
    pendingSamples_ = 0;
    sendInputIndex_ = 0;
    nextSendOutputPosition_ = 0.0;
    previousSendSample_[0] = previousSendSample_[1] = 0.0f;
    havePreviousSendSample_ = false;
}

void BridgeProcessor::appendNetworkSample(const float* stereo, uint32_t now) {
    pending_[pendingSamples_++] = sos::pcm16(stereo[0]);
    pending_[pendingSamples_++] = sos::pcm16(stereo[1]);
    if (pendingSamples_ == pending_.size()) {
        network.enqueue(pending_, now);
        pendingSamples_ = 0;
    }
}

void BridgeProcessor::resampleSendSample(const float* stereo, uint32_t now) {
    if (!havePreviousSendSample_) {
        previousSendSample_[0] = stereo[0];
        previousSendSample_[1] = stereo[1];
        havePreviousSendSample_ = true;
        appendNetworkSample(stereo, now);
        nextSendOutputPosition_ = sendStep_;
        return;
    }

    ++sendInputIndex_;
    const double currentPosition = double(sendInputIndex_);
    while (nextSendOutputPosition_ <= currentPosition + 1.0e-9) {
        const auto fraction = float(std::clamp(
            nextSendOutputPosition_ - (currentPosition - 1.0), 0.0, 1.0));
        // One shared phase for both channels, so resampling cannot smear the image.
        const float mixed[2]{
            previousSendSample_[0] + (stereo[0] - previousSendSample_[0]) * fraction,
            previousSendSample_[1] + (stereo[1] - previousSendSample_[1]) * fraction};
        appendNetworkSample(mixed, now);
        nextSendOutputPosition_ += sendStep_;
    }
    previousSendSample_[0] = stereo[0];
    previousSendSample_[1] = stereo[1];
}

bool BridgeProcessor::isBusesLayoutSupported(const BusesLayout& layout) const {
    const auto out = layout.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo()) &&
           out == layout.getMainInputChannelSet();
}

void BridgeProcessor::prepareToPlay(double rate, int) {
    dawSampleRate_ = rate > 0.0 ? rate : double(sos::kSampleRate);
    dawSampleRateHz_.store(uint32_t(std::lround(dawSampleRate_)));
    sendStep_ = std::max(0.0001, dawSampleRate_ / double(sos::kSampleRate));
    network.setReceiveSampleRate(dawSampleRate_);
    const bool offline = isNonRealtime();
    offline_.store(offline);
    network.setEnabled(!sending && enabledParam_->load() > 0.5f && !offline);
    network.clearReceive();
    resetSendResampler();
    lastBlockMs_ = 0;
    wasActive_ = false;
    gain_.reset(dawSampleRate_, 0.02);
    gain_.setCurrentAndTargetValue(juce::Decibels::decibelsToGain(gainParam_->load()));
}

void BridgeProcessor::releaseResources() {
    network.setEnabled(false);
    resetSendResampler();
    wasActive_ = false;
}

void BridgeProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    midi.clear();
    const bool offline = isNonRealtime();
    offline_ = offline;
    const bool active = enabledParam_->load() > 0.5f && !offline;
    network.setEnabled(active);
    const auto now = juce::Time::getMillisecondCounter();
    const auto maxGap = std::max(uint32_t(250),
        uint32_t(double(buffer.getNumSamples()) * 3000.0 / dawSampleRate_));
    if (active != wasActive_ || uint32_t(now - lastBlockMs_) > maxGap) {
        resetSendResampler();
        network.clearReceive();
        wasActive_ = active;
    }
    lastBlockMs_ = now;
    gain_.setTargetValue(juce::Decibels::decibelsToGain(gainParam_->load()));
    const int channels = buffer.getNumChannels();
    if (channels == 0) return;

    if constexpr (sending) {
        const int inputChannels = std::min(getTotalNumInputChannels(), channels);
        if (active && network.connected() && inputChannels > 0) {
            for (int i = 0; i < buffer.getNumSamples(); ++i) {
                const auto gain = gain_.getNextValue();
                const auto left = buffer.getSample(0, i);
                // A mono bus feeds both network channels, mirroring Return's fold.
                const float stereo[2]{
                    left * gain,
                    (inputChannels > 1 ? buffer.getSample(1, i) : left) * gain};
                resampleSendSample(stereo, now);
            }
        } else {
            resetSendResampler();
            gain_.skip(buffer.getNumSamples());
        }
    } else {
        network.setReceiveTargetMs(uint32_t(bufferMsParam_->load()));
        network.prepareReceive();
        if (!active || !network.connected()) {
            network.clearReceive();
            buffer.clear();
            gain_.skip(buffer.getNumSamples());
            return;
        }
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            const auto gain = gain_.getNextValue();
            float stereo[2]{0.0f, 0.0f};
            network.receiveSamples(stereo);
            const auto left = std::clamp(stereo[0] * gain, -1.0f, 1.0f);
            const auto right = std::clamp(stereo[1] * gain, -1.0f, 1.0f);
            if (channels > 1) {
                buffer.setSample(0, i, left);
                buffer.setSample(1, i, right);
                // Exotic layouts keep the mono fold for the extra channels.
                const auto mono = (left + right) * 0.5f;
                for (int ch = 2; ch < channels; ++ch) buffer.setSample(ch, i, mono);
            } else {
                buffer.setSample(0, i, (left + right) * 0.5f);
            }
        }
    }
}

void BridgeProcessor::processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    network.setEnabled(false);
    network.clearReceive();
    resetSendResampler();
    wasActive_ = false;
    midi.clear();
    if constexpr (!sending) buffer.clear();
}

juce::String BridgeProcessor::displayStatus() const {
    const bool chinese = uiChinese_.load(std::memory_order_relaxed);
    if (offline_.load())
        return chinese ? utf8("离线导出：网络音频已禁用")
                       : "Offline export: network audio is disabled";
    if (enabledParam_->load() < 0.5f)
        return chinese ? utf8("网络已禁用") : "Network disabled";
    auto status = network.status(chinese);
    const auto rate = dawSampleRateHz_.load();
    if (rate != sos::kSampleRate) {
        status += sending
            ? (chinese ? utf8(" | 重采样 ") + juce::String(rate) + utf8(" -> 48000 Hz")
                       : " | Resampling " + juce::String(rate) + " -> 48000 Hz")
            : (chinese ? utf8(" | 重采样 48000 -> ") + juce::String(rate) + utf8(" Hz")
                       : " | Resampling 48000 -> " + juce::String(rate) + " Hz");
    }
    return status;
}

void BridgeProcessor::getStateInformation(juce::MemoryBlock& destination) {
    auto state = parameters.copyState();
    state.setProperty("device", network.preferredDevice(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary(*xml, destination);
}

void BridgeProcessor::setStateInformation(const void* data, int size) {
    const auto xml = getXmlFromBinary(data, size);
    if (!xml || !xml->hasTagName(parameters.state.getType())) return;
    auto state = juce::ValueTree::fromXml(*xml);
    if (!state.isValid()) return;
    network.setPreferredDevice(state.getProperty("device").toString());
    parameters.replaceState(state);
    if constexpr (!sending)
        network.setEnabled(enabledParam_->load() > 0.5f && !offline_.load());
}

juce::AudioProcessorEditor* BridgeProcessor::createEditor() { return new BridgeEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new BridgeProcessor(); }
