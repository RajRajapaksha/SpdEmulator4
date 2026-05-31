#include "AppState.h"

AppState::AppState() { resetToDefault(); }

void AppState::resetToDefault()
{
    for (int i = 0; i < 8; ++i)
    {
        PadData d;
        d.name = "Pad " + juce::String (i+1);
        d.midiNote = 60 + i;
        d.keyboardKey = "ASDFGHJK"[i];
        padManager.setPadData (i, d);
    }
    sendChangeMessage();
}

void AppState::loadFromXml (const juce::XmlElement* xml)
{
    auto padsXml = xml->getChildByName ("Pads");
    if (padsXml)
        padManager.loadFromValueTree (juce::ValueTree::fromXml (*padsXml));
    currentPatch = xml->getIntAttribute ("patchIndex", 0);
}

std::unique_ptr<juce::XmlElement> AppState::saveToXml() const
{
    auto xml = std::make_unique<juce::XmlElement> ("AppState");
    xml->setAttribute ("patchIndex", currentPatch);
    xml->addChildElement (padManager.saveToValueTree().createXml().release());
    return xml;
}

void AppState::setCurrentPatchIndex (int idx)
{
    currentPatch = idx;
    sendChangeMessage();
}
