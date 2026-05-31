#include "DrumSynthesizer.h"

DrumSynthesizer::DrumSynthesizer()
{
    voiceManager = std::make_unique<VoiceManager>();
    for (auto& p : pads)
        p.sample = nullptr;
}

DrumSynthesizer::~DrumSynthesizer() = default;

void DrumSynthesizer::prepareToPlay (double sr, int /*maxBlockSize*/)
{
    sampleRate = sr;
    voiceManager->prepareToPlay (sr);
}

void DrumSynthesizer::releaseResources()
{
    voiceManager->releaseResources();
}

void DrumSynthesizer::renderNextBlock (float** outputBuffer, int numChannels, int numSamples)
{
    for (int ch = 0; ch < numChannels; ++ch)
        juce::FloatVectorOperations::clear (outputBuffer[ch], numSamples);
    
    voiceManager->render (outputBuffer, numChannels, numSamples);
}

void DrumSynthesizer::noteOn (int padIndex, float velocity)
{
    if (padIndex < 0 || padIndex >= 8) return;
    const auto& pad = pads[padIndex];
    if (pad.sample == nullptr) return;
    
    float gain = pad.level * juce::jlimit (0.0f, 1.0f, velocity);
    voiceManager->startVoice (pad.sample, gain, pad.pitch, pad.decay);
}

void DrumSynthesizer::noteOff (int /*padIndex*/, float /*velocity*/) {}

void DrumSynthesizer::setPadLevel (int padIndex, float level)
{
    if (padIndex >= 0 && padIndex < 8)
        pads[padIndex].level = level;
}

void DrumSynthesizer::setPadSample (int padIndex, juce::AudioBuffer<float>* sample)
{
    if (padIndex >= 0 && padIndex < 8)
        pads[padIndex].sample = sample;
}
