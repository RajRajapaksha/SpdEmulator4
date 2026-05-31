#include "DrumPad.h"
#include "MainComponent.h"

extern AudioEngine* gAudioEngine;

DrumPad::DrumPad (int idx) : padIndex (idx)
{
    setInterceptsMouseClicks (true, false);
}

void DrumPad::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().reduced (4);
    g.setColour (triggered ? juce::Colours::red : juce::Colours::lightgrey);
    g.fillRoundedRectangle (bounds.toFloat(), 8.0f);
    g.setColour (juce::Colours::black);
    g.drawText (padName, bounds, juce::Justification::centred);
}

void DrumPad::mouseDown (const juce::MouseEvent&)
{
    trigger();
}

void DrumPad::trigger()
{
    if (gAudioEngine)
        gAudioEngine->triggerPad (padIndex, 1.0f);
    triggered = true;
    repaint();
    resetTimer.startTimer (50);
}

void DrumPad::setPadName (const juce::String& name)
{
    padName = name;
    repaint();
}

void DrumPad::setMidiNote (int) {}
void DrumPad::setKeyboardKey (int) {}
