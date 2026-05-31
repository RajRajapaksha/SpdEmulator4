#include "VoiceManager.h"

VoiceManager::VoiceManager()
{
    for (auto& v : voices)
        v.reset();
}

VoiceManager::~VoiceManager() = default;

void VoiceManager::prepareToPlay (double /*sampleRate*/) {}

void VoiceManager::releaseResources() {}

void VoiceManager::render (float** outputBuffer, int numChannels, int numSamples)
{
    for (int i = 0; i < MAX_VOICES; ++i)
    {
        if (voices[i].isActive())
            voices[i].render (outputBuffer, numChannels, numSamples);
    }
    currentFrame += numSamples;
}

void VoiceManager::startVoice (juce::AudioBuffer<float>* sample, float gain, float pitch, float decay)
{
    int idx = findFreeVoice();
    if (idx == -1)
        idx = stealOldestVoice();
    if (idx == -1) return;
    
    voices[idx].start (sample, gain, pitch, decay, currentFrame);
}

int VoiceManager::findFreeVoice()
{
    for (int i = 0; i < MAX_VOICES; ++i)
        if (! voices[i].isActive())
            return i;
    return -1;
}

int VoiceManager::stealOldestVoice()
{
    uint64_t oldestFrame = UINT64_MAX;
    int oldestIdx = -1;
    for (int i = 0; i < MAX_VOICES; ++i)
    {
        if (voices[i].isActive() && voices[i].getStartFrame() < oldestFrame)
        {
            oldestFrame = voices[i].getStartFrame();
            oldestIdx = i;
        }
    }
    if (oldestIdx != -1)
        killVoice (oldestIdx);
    return oldestIdx;
}

void VoiceManager::killVoice (int idx)
{
    voices[idx].reset();
}
