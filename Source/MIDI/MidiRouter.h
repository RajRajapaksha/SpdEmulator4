#pragma once
#include <JuceHeader.h>
#include "Utils/LockFreeQueue.h"

class MidiRouter
{
public:
    MidiRouter();
    void routeMidiMessage (const juce::MidiMessage& msg);
    void setNoteToPad (int midiNote, int padIndex);
    void setKeyToPad (int keyCode, int padIndex);
    
    struct Trigger { int pad; float velocity; };
    bool getNextTrigger (Trigger& out);
    
private:
    int noteToPad[128];
    int keyToPad[256];
    LockFreeQueue<Trigger, 128> triggerQueue;
    
    void mapDefault();
};
