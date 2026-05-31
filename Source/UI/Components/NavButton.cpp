#include "NavButton.h"

NavButton::NavButton (const juce::String& text) : juce::TextButton (text)
{
    setColour (TextButton::buttonColourId, juce::Colours::darkgrey);
    setColour (TextButton::textColourOffId, juce::Colours::white);
}
