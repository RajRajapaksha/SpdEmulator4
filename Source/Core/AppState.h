#pragma once
#include <JuceHeader.h>
#include "PadEngine/PadManager.h"

class AppState : public juce::ChangeBroadcaster
{
public:
    AppState();
    void resetToDefault();
    void loadFromXml (const juce::XmlElement* xml);
    std::unique_ptr<juce::XmlElement> saveToXml() const;
    
    void setCurrentPatchIndex (int idx);
    int getCurrentPatchIndex() const { return currentPatch; }
    
    PadData getPadData (int index) const { return padManager.getPadData (index); }
    void setPadData (int index, const PadData& data) { padManager.setPadData (index, data); sendChangeMessage(); }
    
private:
    PadManager padManager;
    int currentPatch = 0;
};
