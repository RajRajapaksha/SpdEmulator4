#pragma once
#include <JuceHeader.h>
#include "UI/Components/DrumPad.h"
#include "UI/Components/SevenSegDisplay.h"
#include "UI/Components/NavButton.h"
#include "Core/AppState.h"
#include "Audio/AudioEngine.h"

class MainComponent : public juce::Component,
                      public juce::ChangeListener
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void changeListenerCallback (juce::ChangeBroadcaster*) override;

private:
    std::unique_ptr<AudioEngine> audioEngine;
    std::unique_ptr<AppState> appState;
    
    std::unique_ptr<SevenSegDisplay> sevenSeg;
    std::unique_ptr<NavButton> upBtn, downBtn, enterBtn, exitBtn;
    std::unique_ptr<DrumPad> pads[8];

    void updatePadParameters();
    void loadDefaultPatch();
};
