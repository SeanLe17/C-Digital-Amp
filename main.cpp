#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "AudioEngine.h"
#include "DelayLine.h"

class MainComponent : public juce::AudioAppComponent
{
public:
    MainComponent()
    {
        addAndMakeVisible(gain); //creates the slider
        gain.setRange(0.0, 2.0, 0.01); // slider goes from 0 to 2x amplifaciton in 0.01 steps
        gain.setValue(1.0); //starts the slider at 1

        addAndMakeVisible(volume);
        volume.setRange(0.0, 1.0, 0.01);  // output level
        volume.setValue(0.5);

        addAndMakeVisible(tone);
        tone.setRange(0.0, 1.0, 0.01);  // output level
        tone.setValue(0.5);

        addAndMakeVisible(bypassButton); 
        bypassButton.setClickingTogglesState(true);

        addAndMakeVisible(gainLabel);
        gainLabel.setText("Drive", juce::dontSendNotification);

        addAndMakeVisible(volumeLabel);
        volumeLabel.setText("Volume", juce::dontSendNotification);  

        addAndMakeVisible(toneLabel);
        toneLabel.setText("Tone", juce::dontSendNotification);  

        setSize(400, 120); // size of the window
        setAudioChannels(2, 2); // request 2 inputs, 2 outputs
         addAndMakeVisible(audioSettings);
setSize(500, 300);
setAudioChannels(2, 2);

    }

    ~MainComponent() override { shutdownAudio(); } //turn off audio before closing app

   void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override
{
    juce::Logger::writeToLog("sampleRate=" + juce::String(sampleRate)
        + " samplesPerBlockExpected=" + juce::String(samplesPerBlockExpected));

    auto* device = deviceManager.getCurrentAudioDevice();
    engine.prepare(sampleRate);


}

    void getNextAudioBlock(const juce::AudioSourceChannelInfo& info) override //juce brings in info as an argument
    {
        if (info.buffer->getNumChannels() < 1)
    {
        info.clearActiveBufferRegion();
        return;
    }

    engine.setGain((float) gain.getValue());
    engine.setVolume((float)volume.getValue());
    engine.setTone((float)tone.getValue());
    engine.setBypass(bypassButton.getToggleState());

    const float* inL = info.buffer->getReadPointer(0, info.startSample); // const float* creates a pointer that cannot be changed
                                                                        // maintains an "original signal"
                                                                        // ONLY gives the address of the first sample
    float* outL = info.buffer->getWritePointer(0, info.startSample); // float* creates a pointer that we can write over (actually process and modify)

    const float* inR = (info.buffer->getNumChannels() > 1)
        ? info.buffer->getReadPointer(1, info.startSample) // C++ if statement
        : nullptr;                                          // ? execute if true : execute if false

    float* outR = (info.buffer->getNumChannels() > 1)
        ? info.buffer->getWritePointer(1, info.startSample)
        : nullptr;

    engine.processBlock(inL, inR, outL, outR, info.numSamples); //numSamples tells how big to make the buffer


        
    }

    void releaseResources() override {} //runs when audio stops

    void resized() override
    {
        gainLabel.setBounds(20, 20, 60, 20);
        gain.setBounds(80, 20, getWidth() - 100, 20);

        volumeLabel.setBounds(20, 60, 60, 20);
        volume.setBounds(80, 60, getWidth() - 100, 20);

        toneLabel.setBounds(20, 100, 60, 20);
        tone.setBounds(80, 100, getWidth() - 100, 20);

        bypassButton.setBounds(20, 140, 100, 30);

        audioSettings.setBounds(20, 190, getWidth() - 40, 280);
    }

private:
    juce::Slider gain { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight }; //creates the slider
    juce::Slider volume { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
    juce::Slider tone { juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight };
    juce::TextButton bypassButton { "Bypass" };

    juce::Label gainLabel;
    juce::Label volumeLabel;
    juce::Label toneLabel;

    AudioEngine engine;
    juce::AudioDeviceSelectorComponent audioSettings {
    deviceManager,
    1, 2,   // min/max input channels
    1, 2,   // min/max output channels
    false,
    false,
    true,
    false
};
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow()
        : DocumentWindow("PassThroughApp",
                         juce::Desktop::getInstance().getDefaultLookAndFeel()
                             .findColour(juce::ResizableWindow::backgroundColourId),
                         DocumentWindow::allButtons)
    {
        setUsingNativeTitleBar(true);
        setContentOwned(new MainComponent(), true); // Put a MainComponent in the window
        setResizable(true, true);
        centreWithSize(getWidth(), getHeight());
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }
};

class PassThroughApp : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override       { return "PassThroughApp"; }
    const juce::String getApplicationVersion() override    { return "0.1.0"; }

    void initialise(const juce::String&) override { window.reset(new MainWindow()); }
    void shutdown() override { window = nullptr; }

private:
    std::unique_ptr<MainWindow> window;
};

START_JUCE_APPLICATION(PassThroughApp)