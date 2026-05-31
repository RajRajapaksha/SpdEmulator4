#pragma once
#include "DrumVoice.h"

class VoiceManager
{
public:
    VoiceManager();
    ~VoiceManager();
    
    void prepareToPlay (double sampleRate);
    void releaseResources();
    void render (float** outputBuffer, int numChannels, int numSamples);
    
    void startVoice (juce::AudioBuffer<float>* sample, float gain, float pitch, float decay);
    
private:
    static constexpr int MAX_VOICES = 32;
    DrumVoice voices[MAX_VOICES];
    uint64_t currentFrame = 0;
    
    int findFreeVoice();
    int stealOldestVoice();
    void killVoice (int idx);
};
