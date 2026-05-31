#include "PadData.h"

juce::ValueTree PadData::toValueTree() const
{
    juce::ValueTree vt ("Pad");
    vt.setProperty ("name", name, nullptr);
    vt.setProperty ("samplePath", samplePath, nullptr);
    vt.setProperty ("level", level, nullptr);
    vt.setProperty ("pitch", pitch, nullptr);
    vt.setProperty ("decay", decay, nullptr);
    vt.setProperty ("effectSend", effectSend, nullptr);
    vt.setProperty ("midiNote", midiNote, nullptr);
    vt.setProperty ("keyboardKey", keyboardKey, nullptr);
    return vt;
}

void PadData::fromValueTree (const juce::ValueTree& vt)
{
    name         = vt.getProperty ("name", name);
    samplePath   = vt.getProperty ("samplePath", samplePath);
    level        = vt.getProperty ("level", level);
    pitch        = vt.getProperty ("pitch", pitch);
    decay        = vt.getProperty ("decay", decay);
    effectSend   = vt.getProperty ("effectSend", effectSend);
    midiNote     = vt.getProperty ("midiNote", midiNote);
    keyboardKey  = vt.getProperty ("keyboardKey", keyboardKey);
}
