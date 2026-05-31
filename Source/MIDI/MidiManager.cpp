#include "MidiManager.h"

MidiManager::MidiManager (MidiRouter& r) : router(r) {}
MidiManager::~MidiManager() { disable(); }

void MidiManager::enable (const juce::String& deviceName)
{
    auto devices = juce::MidiInput::getAvailableDevices();
    for (const auto& dev : devices)
    {
        if (deviceName.isEmpty() || dev.name == deviceName)
        {
            midiInput = juce::MidiInput::openDevice (dev.identifier, this);
            if (midiInput)
            {
                midiInput->start();
                break;
            }
        }
    }
}

void MidiManager::disable()
{
    if (midiInput)
        midiInput->stop();
    midiInput.reset();
}

void MidiManager::handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage& message)
{
    if (message.isNoteOn() || message.isNoteOff())
        router.routeMidiMessage (message);
}
