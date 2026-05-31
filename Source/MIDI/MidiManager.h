#pragma once
#include <JuceHeader.h>
#include "MidiRouter.h"
#include "Utils/LockFreeQueue.h"

class MidiManager : public juce::MidiInputCallback
{
public:
    MidiManager (MidiRouter& router);
    ~MidiManager();
    
    void enable (const juce::String& deviceName = {});
    void disable();
    
    void handleIncomingMidiMessage (juce::MidiInput* source, const juce::MidiMessage& message) override;
    
private:
    MidiRouter& router;
    std::unique_ptr<juce::MidiInput> midiInput;
    LockFreeQueue<juce::MidiMessage, 256> midiQueue;
    void processQueue();
};
