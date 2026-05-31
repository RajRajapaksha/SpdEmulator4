#pragma once
#include <JuceHeader.h>
#include <unordered_map>
#include <memory>

class SampleCache
{
public:
    static SampleCache& getInstance();
    
    void loadSampleAsync (const juce::File& file, std::function<void(juce::AudioBuffer<float>*)> callback);
    juce::AudioBuffer<float>* getSample (const juce::File& file);
    
private:
    SampleCache() = default;
    struct Entry {
        std::unique_ptr<juce::AudioBuffer<float>> buffer;
        std::atomic<bool> loading = false;
    };
    std::unordered_map<juce::File, Entry> cache;
    juce::CriticalSection cacheLock;
    
    void loadInternal (const juce::File& file);
};
