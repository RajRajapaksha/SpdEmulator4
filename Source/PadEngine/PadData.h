#pragma once
#include <JuceHeader.h>

struct PadData
{
    juce::String name = "Pad";
    juce::String samplePath;
    float level = 1.0f;
    float pitch = 1.0f;
    float decay = 0.5f;
    float effectSend = 0.0f;
    int midiNote = 60;
    int keyboardKey = -1;
    
    juce::ValueTree toValueTree() const;
    void fromValueTree (const juce::ValueTree& tree);
};
