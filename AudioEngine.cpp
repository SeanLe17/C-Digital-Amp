#include "AudioEngine.h"
#include <cmath>
#include <iostream>

// void AudioEngine::processBlock(const float* inL, const float* inR,
//                                float* outL, float* outR,
//                                int numSamples)
// {
//     for (int i = 0; i < numSamples; ++i)
//     {
//         const float xL = inL[i];
//         const float xR = (inR != nullptr) ? inR[i] : xL;

//         float yL = std::tanh(xL * gain * 20.0f);
//         outL[i] = yL * 0.5f;

//         if (outR != nullptr)
//         {
//             float yR = std::tanh(xR * gain * 20.0f);
//             outR[i] = yR * 0.5f;
//         }
//     }
// }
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

void AudioEngine::processBlock(const float* inL, const float* inR,
                               float* outL, float* outR,
                               int numSamples)
{
    for (int i = 0; i < numSamples; ++i)
    {
        const float x = inL[i]; // mono mic input
        if(bypass){
            outL[i] = x;

        if (outR != nullptr)
            outR[i] = x;

        continue;

        }

        // Apply Distortion
        const float drive = gain * 100.0f;
        const float level = volume * 5.0f;
        const float distorted = std::tanh(x * drive) * 0.5f;
        

        // Apply Tone
        const float alpha = 0.1f + tone * 0.89f;
        float filtered =
        alpha * prevL +
        (1.0f - alpha) * distorted;

        prevL = filtered;

        //Apply volume
        const float out = filtered * level;
        outL[i] = out;

        if (outR != nullptr)
            outR[i] = out;
    }
}