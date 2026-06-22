#include "DelayLine.h"

void DelayLine::prepare(double newSampleRate, float maxDelaySeconds)
{
    sampleRate = newSampleRate; // copies system sample rate

    const int bufferSize = static_cast<int>(sampleRate * maxDelaySeconds); //How many samples the buffer needs to store
    buffer.assign(bufferSize, 0.0f); //Create a buffer with bufferSize elements full of 0.0s

    writeIndex = 0;
    setDelayTime(0.4f); // 400 ms default
}

void DelayLine::setDelayTime(float seconds) // Determines how many samples in the past to play
{
    delaySamples = static_cast<int>(seconds * sampleRate); // How many samples ago is this delay time

    if (delaySamples < 1)
        delaySamples = 1;

    if (!buffer.empty() && delaySamples >= static_cast<int>(buffer.size()))
        delaySamples = static_cast<int>(buffer.size()) - 1;
}

void DelayLine::setMix(float newMix)
{
    mix = newMix;

    if (mix < 0.0f)
        mix = 0.0f;

    if (mix > 1.0f)
        mix = 1.0f;
}

float DelayLine::processSample(float input)
{
    if (buffer.empty())
        return input;

    int readIndex = writeIndex - delaySamples; //Where the delayed sample is stored

    if (readIndex < 0)
        readIndex += static_cast<int>(buffer.size()); //Wraparound effect of circular buffer

    const float delayedSample = buffer[readIndex]; //Individual sample at this index

    buffer[writeIndex] = input; //Fill the buffer with the current sample

    writeIndex++;

    if (writeIndex >= static_cast<int>(buffer.size()))
        writeIndex = 0; //Wraparound behavior

    return input + delayedSample * mix; //Stacks input with delay
}