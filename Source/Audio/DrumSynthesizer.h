#pragma once
#include "VoiceManager.h"

class DrumSynthesizer
{
public:
    DrumSynthesizer();
    ~DrumSynthesizer();
    
    void prepareToPlay (double sampleRate, int maxBlockSize);
    void releaseResources();
    void renderNextBlock (float** outputBuffer, int numChannels, int numSamples);
    
    void noteOn (int padIndex, float velocity);
    void noteOff (int padIndex, float velocity = 0.0f);
    
    void setPadLevel (int padIndex, float level);
    void setPadSample (int padIndex, juce::AudioBuffer<float>* sample);
    
private:
    std::unique_ptr<VoiceManager> voiceManager;
    struct PadRuntime
    {
        float level = 1.0f;
        float pitch = 1.0f;
        float decay = 0.5f;
        juce::AudioBuffer<float>* sample = nullptr;
        int midiNote = 60;
        int keyboardKey = -1;
    };
    PadRuntime pads[8];
    
    double sampleRate = 44100.0;
};
