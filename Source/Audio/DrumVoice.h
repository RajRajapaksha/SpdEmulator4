#pragma once
#include <JuceHeader.h>

class DrumVoice
{
public:
    DrumVoice();
    void reset();
    void start (juce::AudioBuffer<float>* sample, float gain, float pitch, float decay, uint64_t startFrame);
    void render (float** outputBuffer, int numChannels, int numSamples);
    bool isActive() const noexcept { return active; }
    uint64_t getStartFrame() const noexcept { return startFrame; }
    
private:
    bool active = false;
    juce::AudioBuffer<float>* sample = nullptr;
    double readPosition = 0.0;
    float gain = 0.0f;
    float pitch = 1.0f;
    float decayFactor = 0.999f;
    uint64_t startFrame = 0;
    int sampleLength = 0;
};
