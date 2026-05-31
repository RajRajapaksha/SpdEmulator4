#include "MidiRouter.h"

MidiRouter::MidiRouter()
{
    std::fill_n (noteToPad, 128, -1);
    std::fill_n (keyToPad, 256, -1);
    mapDefault();
}

void MidiRouter::mapDefault()
{
    for (int i = 0; i < 8; ++i)
        noteToPad[60 + i] = i;
    int keys[] = { 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K' };
    for (int i = 0; i < 8; ++i)
        keyToPad[keys[i]] = i;
}

void MidiRouter::routeMidiMessage (const juce::MidiMessage& msg)
{
    if (msg.isNoteOn())
    {
        int note = msg.getNoteNumber();
        int pad = noteToPad[note];
        if (pad >= 0)
            triggerQueue.enqueue ({pad, msg.getFloatVelocity()});
    }
}

void MidiRouter::setNoteToPad (int midiNote, int padIndex)
{
    if (midiNote >= 0 && midiNote < 128 && padIndex >= 0 && padIndex < 8)
        noteToPad[midiNote] = padIndex;
}

void MidiRouter::setKeyToPad (int keyCode, int padIndex)
{
    if (keyCode >= 0 && keyCode < 256 && padIndex >=0 && padIndex <8)
        keyToPad[keyCode] = padIndex;
}

bool MidiRouter::getNextTrigger (Trigger& out)
{
    return triggerQueue.dequeue (out);
}
