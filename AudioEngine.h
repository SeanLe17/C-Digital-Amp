#pragma once

class AudioEngine
{
public:
    void setGain(float newGain);
    void setVolume(float newVolume);
    void setBypass(bool newBypass);
    void setTone(float newTone);
    void processBlock(const float* inL, const float* inR,
                      float* outL, float* outR,
                      int numSamples);

private:
    float gain = 1.0f;
    float volume = 0.5f;
    bool bypass = false;
    float tone = 0.5f;
    float prevL = 0.0f;
    float prevR = 0.0f;
};