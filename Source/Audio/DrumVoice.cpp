#include "DrumVoice.h"
#include <cmath>

DrumVoice::DrumVoice() = default;

void DrumVoice::reset()
{
    active = false;
    sample = nullptr;
    readPosition = 0.0;
    gain = 0.0f;
    startFrame = 0;
}

void DrumVoice::start (juce::AudioBuffer<float>* s, float g, float p, float decaySec, uint64_t frame)
{
    sample = s;
    gain = g;
    pitch = p;
    startFrame = frame;
    active = (sample != nullptr && sample->getNumSamples() > 0);
    readPosition = 0.0;
    sampleLength = active ? sample->getNumSamples() : 0;
    
    if (decaySec > 0.0f)
        decayFactor = std::pow (0.001f, 1.0f / (decaySec * 44100.0f));
    else
        decayFactor = 1.0f;
}

void DrumVoice::render (float** outputBuffer, int numChannels, int numSamples)
{
    if (! active || sample == nullptr) return;
    
    const float* src = sample->getReadPointer(0);
    int srcLen = sampleLength;
    int srcChannels = sample->getNumChannels();
    
    for (int frame = 0; frame < numSamples; ++frame)
    {
        int pos = (int) readPosition;
        if (pos >= srcLen)
        {
            active = false;
            break;
        }
        
        float sampleVal = src[pos];
        if (srcChannels > 1)
            sampleVal = (sampleVal + sample->getReadPointer(1)[pos]) * 0.5f;
        
        float out = sampleVal * gain;
        
        for (int ch = 0; ch < numChannels; ++ch)
            outputBuffer[ch][frame] += out;
        
        readPosition += pitch;
        gain *= decayFactor;
    }
}
