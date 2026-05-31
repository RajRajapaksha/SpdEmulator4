#include "AudioEngine.h"
#include "Utils/ThreadUtilities.h"

AudioEngine::AudioEngine()
{
    synth = std::make_unique<DrumSynthesizer>();
}

AudioEngine::~AudioEngine()
{
    shutdown();
}

void AudioEngine::initialiseASIO()
{
    juce::AudioDeviceManager::AudioDeviceSetup setup;
    setup.outputDeviceName = "ASIO";
    setup.useDefaultOutputDevice = false;
    setup.outputChannels = juce::AudioChannelSet::stereo();
    setup.sampleRate = 44100.0;
    setup.bufferSize = 128;
    
    auto result = deviceManager.initialiseWithDefaultDevices (0, 2);
    if (! result.isEmpty())
        jassertfalse;
    
    deviceManager.addAudioCallback (this);
    ThreadUtilities::setRealtimePriority();
}

void AudioEngine::shutdown()
{
    deviceManager.removeAudioCallback (this);
    deviceManager.closeAudioDevice();
}

void AudioEngine::audioDeviceIOCallback (const float** /*input*/, int /*numInputs*/,
                                         float** output, int numOutputs, int numSamples)
{
    applyPendingUpdates();
    
    TriggerEvent ev;
    while (triggerQueue.dequeue (ev))
        synth->noteOn (ev.pad, ev.vel);
    
    synth->renderNextBlock (output, numOutputs, numSamples);
}

void AudioEngine::audioDeviceAboutToStart (juce::AudioIODevice* device)
{
    synth->prepareToPlay (device->getCurrentSampleRate(), device->getCurrentBufferSizeSamples());
}

void AudioEngine::audioDeviceStopped()
{
    synth->releaseResources();
}

void AudioEngine::triggerPad (int padIndex, float velocity)
{
    triggerQueue.enqueue ({padIndex, velocity});
}

void AudioEngine::setPadSample (int padIndex, juce::AudioBuffer<float>* sample)
{
    paramQueue.enqueue ({padIndex, -1.0f, sample});
}

void AudioEngine::setPadLevel (int padIndex, float level)
{
    paramQueue.enqueue ({padIndex, level, nullptr});
}

void AudioEngine::applyPendingUpdates()
{
    ParamUpdate upd;
    while (paramQueue.dequeue (upd))
    {
        if (upd.level >= 0.0f)
            synth->setPadLevel (upd.pad, upd.level);
        if (upd.sample != nullptr)
            synth->setPadSample (upd.pad, upd.sample);
    }
}
