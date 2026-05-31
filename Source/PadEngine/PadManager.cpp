#include "PadManager.h"

PadManager::PadManager() = default;

void PadManager::setPadData (int index, const PadData& data)
{
    if (index >=0 && index < 8)
        pads[index] = data;
}

const PadData& PadManager::getPadData (int index) const
{
    static PadData dummy;
    return (index >=0 && index < 8) ? pads[index] : dummy;
}

void PadManager::loadFromValueTree (const juce::ValueTree& root)
{
    for (int i = 0; i < 8; ++i)
    {
        auto child = root.getChildWithName ("Pad").getChild (i);
        if (child.isValid())
            pads[i].fromValueTree (child);
    }
}

juce::ValueTree PadManager::saveToValueTree() const
{
    juce::ValueTree root ("PadManager");
    for (const auto& pad : pads)
        root.appendChild (pad.toValueTree(), nullptr);
    return root;
}
