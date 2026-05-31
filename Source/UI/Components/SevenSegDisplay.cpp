#include "SevenSegDisplay.h"

SevenSegDisplay::SevenSegDisplay() { setOpaque (false); }

void SevenSegDisplay::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);
    g.setColour (juce::Colours::orangered);
    g.setFont (font);
    juce::String text = juce::String (value).paddedLeft ('0', 3);
    g.drawText (text, getLocalBounds(), juce::Justification::centred);
}

void SevenSegDisplay::setNumber (int num)
{
    value = juce::jlimit (0, 999, num);
    repaint();
}
