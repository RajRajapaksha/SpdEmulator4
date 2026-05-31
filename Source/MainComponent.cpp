#include "MainComponent.h"
#include "Core/PatchManager.h"

// Global pointer for DrumPad access (simplified)
AudioEngine* gAudioEngine = nullptr;

MainComponent::MainComponent()
{
    // Audio engine (ASIO mandatory)
    audioEngine = std::make_unique<AudioEngine>();
    audioEngine->initialiseASIO();
    gAudioEngine = audioEngine.get();
    
    // App state (UI + config)
    appState = std::make_unique<AppState>();
    appState->addChangeListener(this);
    
    // Seven segment display
    sevenSeg = std::make_unique<SevenSegDisplay>();
    addAndMakeVisible (sevenSeg.get());
    
    // Navigation buttons
    upBtn    = std::make_unique<NavButton>("UP");
    downBtn  = std::make_unique<NavButton>("DOWN");
    enterBtn = std::make_unique<NavButton>("ENTER");
    exitBtn  = std::make_unique<NavButton>("EXIT");
    
    addAndMakeVisible (upBtn.get());
    addAndMakeVisible (downBtn.get());
    addAndMakeVisible (enterBtn.get());
    addAndMakeVisible (exitBtn.get());
    
    // Drum pads
    for (int i = 0; i < 8; ++i)
    {
        pads[i] = std::make_unique<DrumPad>(i);
        addAndMakeVisible (pads[i].get());
    }
    
    // Initial patch
    loadDefaultPatch();
    
    setSize (800, 500);
}

MainComponent::~MainComponent()
{
    gAudioEngine = nullptr;
    audioEngine->shutdown();
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::darkgrey);
}

void MainComponent::resized()
{
    auto area = getLocalBounds();
    auto topBar = area.removeFromTop(80);
    sevenSeg->setBounds (topBar.removeFromLeft(120).reduced(10));
    
    auto navArea = topBar.removeFromRight(200);
    upBtn->setBounds   (navArea.removeFromLeft(50).reduced(5));
    downBtn->setBounds (navArea.removeFromLeft(50).reduced(5));
    enterBtn->setBounds (navArea.removeFromLeft(50).reduced(5));
    exitBtn->setBounds  (navArea.removeFromLeft(50).reduced(5));
    
    auto padsArea = area;
    int padWidth = padsArea.getWidth() / 4;
    int padHeight = padsArea.getHeight() / 2;
    for (int row = 0; row < 2; ++row)
        for (int col = 0; col < 4; ++col)
        {
            int idx = row * 4 + col;
            pads[idx]->setBounds (col * padWidth, row * padHeight, padWidth, padHeight);
        }
}

void MainComponent::changeListenerCallback (juce::ChangeBroadcaster*)
{
    updatePadParameters();
    sevenSeg->setNumber (appState->getCurrentPatchIndex() + 1);
}

void MainComponent::updatePadParameters()
{
    for (int i = 0; i < 8; ++i)
    {
        PadData data = appState->getPadData(i);
        pads[i]->setPadName (data.name);
        pads[i]->setMidiNote (data.midiNote);
        pads[i]->setKeyboardKey (data.keyboardKey);
    }
}

void MainComponent::loadDefaultPatch()
{
    PatchManager::loadPatch (appState.get(), 0);
}
