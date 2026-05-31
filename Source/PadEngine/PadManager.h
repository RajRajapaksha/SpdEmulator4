#pragma once
#include "PadData.h"
#include <array>

class PadManager
{
public:
    PadManager();
    void setPadData (int index, const PadData& data);
    const PadData& getPadData (int index) const;
    void loadFromValueTree (const juce::ValueTree& root);
    juce::ValueTree saveToValueTree() const;
    
private:
    std::array<PadData, 8> pads;
};
