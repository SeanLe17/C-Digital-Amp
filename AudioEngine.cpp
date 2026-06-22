#include "AudioEngine.h"
#include <cmath>
#include <iostream>

void AudioEngine::setGain(float newGain)
{
    gain = newGain;
}
void AudioEngine::setVolume(float newVolume)
{
    volume = newVolume;
}
void AudioEngine::setBypass(bool newBypass)
{
    bypass = newBypass;
}
void AudioEngine::setTone(float newTone)
{
    tone = newTone;
}

//Delay
void AudioEngine::prepare(double sampleRate)
{
    delay.prepare(sampleRate, 2.0f); // max 2 seconds
    delay.setDelayTime(0.4f);        // 400 ms
    delay.setMix(0.4f);              // 40% echo
}
void AudioEngine::setDelayTime(float seconds)
{
    delay.setDelayTime(seconds);
}

void AudioEngine::setDelayMix(float mix)
{
    delay.setMix(mix);
}

//Distortion
float AudioEngine::distort(float x){
    const float drive = gain * 100.0f;
    const float distorted = std::tanh(x * drive);
    return distorted;
}
//Tone
float AudioEngine::filter(float x){
    const float alpha = 0.1f + tone * 0.89f;
    float filtered =
        alpha * prevL +
        (1.0f - alpha) * x;
        
        prevL = filtered;

        return filtered;
}
//Volume
float AudioEngine::vol(float x){
        const float level = volume * 5.0f;
        return x * level;
}

void AudioEngine::processBlock(const float* inL, const float* inR,
                               float* outL, float* outR,
                               int numSamples)
{
    for (int i = 0; i < numSamples; ++i) // loop through each sample
    {
        const float x = inL[i]; // mono mic input
        if(bypass){
            outL[i] = x;

        if (outR != nullptr)
            outR[i] = x;

        continue;

        }

        // Apply Distortion
        const float distorted = distort(x);
        // Apply Tone
        const float filtered = filter(distorted);
        //Apply Delay
        const float delayed = delay.processSample(filtered);
        //Apply volume
        const float out = vol(delayed);
        outL[i] = out;

        if (outR != nullptr)
            outR[i] = out;
    }
}