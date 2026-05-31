#pragma once
#include <JuceHeader.h>

class DrumPad : public juce::Component
{
public:
    DrumPad (int index);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void setPadName (const juce::String& name);
    void setMidiNote (int note);
    void setKeyboardKey (int key);
    
private:
    int padIndex;
    juce::String padName;
    bool triggered = false;
    class ResetTimer : public juce::Timer {
    public:
        ResetTimer(DrumPad* p) : pad(p) {}
        void timerCallback() override { pad->triggered = false; pad->repaint(); }
        DrumPad* pad;
    } resetTimer { this };
    
    void trigger();
};
