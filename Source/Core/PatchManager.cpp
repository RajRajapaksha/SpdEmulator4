#include "PatchManager.h"
#include <filesystem>

void PatchManager::loadPatch (AppState* appState, int patchIndex)
{
    juce::File patchFile = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                              .getChildFile ("SPDEmulator/Patches/patch_" + juce::String (patchIndex) + ".xml");
    if (patchFile.existsAsFile())
    {
        auto xml = juce::XmlDocument::parse (patchFile);
        if (xml)
            appState->loadFromXml (xml.get());
    }
    else
    {
        appState->resetToDefault();
    }
    appState->setCurrentPatchIndex (patchIndex);
    appState->sendChangeMessage();
}

void PatchManager::savePatch (AppState* appState, int patchIndex)
{
    juce::File patchDir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                              .getChildFile ("SPDEmulator/Patches");
    patchDir.createDirectory();
    juce::File patchFile = patchDir.getChildFile ("patch_" + juce::String (patchIndex) + ".xml");
    auto xml = appState->saveToXml();
    xml->writeTo (patchFile);
}
