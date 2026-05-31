#include "SampleCache.h"

SampleCache& SampleCache::getInstance()
{
    static SampleCache instance;
    return instance;
}

void SampleCache::loadSampleAsync (const juce::File& file, std::function<void(juce::AudioBuffer<float>*)> callback)
{
    {
        juce::ScopedLock sl (cacheLock);
        auto it = cache.find (file);
        if (it != cache.end() && it->second.buffer != nullptr)
        {
            callback (it->second.buffer.get());
            return;
        }
        if (it != cache.end() && it->second.loading)
            return;
        cache[file].loading = true;
    }
    
    juce::Thread::launch ([this, file, callback] {
        loadInternal (file);
        juce::ScopedLock sl (cacheLock);
        auto& entry = cache[file];
        entry.loading = false;
        callback (entry.buffer.get());
    });
}

juce::AudioBuffer<float>* SampleCache::getSample (const juce::File& file)
{
    juce::ScopedLock sl (cacheLock);
    auto it = cache.find (file);
    if (it != cache.end())
        return it->second.buffer.get();
    return nullptr;
}

void SampleCache::loadInternal (const juce::File& file)
{
    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
    if (reader == nullptr) return;
    
    auto buffer = std::make_unique<juce::AudioBuffer<float>> (reader->numChannels, (int) reader->lengthInSamples);
    reader->read (buffer.get(), 0, (int) reader->lengthInSamples, 0, true, true);
    
    juce::ScopedLock sl (cacheLock);
    cache[file].buffer = std::move (buffer);
}
