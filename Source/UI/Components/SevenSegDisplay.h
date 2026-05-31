#pragma once
#include <JuceHeader.h>

class SevenSegDisplay : public juce::Component
{
public:
    SevenSegDisplay();
    void paint (juce::Graphics&) override;
    void setNumber (int num);
private:
    int value = 0;
    juce::Font font { 36.0f, juce::Font::bold };
};
