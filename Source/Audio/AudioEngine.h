#pragma once
#include <JuceHeader.h>
#include "DrumSynthesizer.h"
#include "Utils/LockFreeQueue.h"

class AudioEngine : public juce::AudioIODeviceCallback
{
public:
    AudioEngine();
    ~AudioEngine();
    
    void initialiseASIO();
    void shutdown();
    
    void audioDeviceIOCallback (const float** inputChannelData, int numInputChannels,
                                float** outputChannelData, int numOutputChannels,
                                int numSamples) override;
    void audioDeviceAboutToStart (juce::AudioIODevice* device) override;
    void audioDeviceStopped() override;
    
    void triggerPad (int padIndex, float velocity);
    void setPadSample (int padIndex, juce::AudioBuffer<float>* sample);
    void setPadLevel (int padIndex, float level);
    
private:
    juce::AudioDeviceManager deviceManager;
    std::unique_ptr<DrumSynthesizer> synth;
    
    struct TriggerEvent { int pad; float vel; };
    LockFreeQueue<TriggerEvent, 256> triggerQueue;
    
    struct ParamUpdate { int pad; float level; juce::AudioBuffer<float>* sample; };
    LockFreeQueue<ParamUpdate, 128> paramQueue;
    
    void applyPendingUpdates();
};
