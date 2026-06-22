#pragma once
#include <vector>

class DelayLine
{
public:
    void prepare(double sampleRate, float maxDelaySeconds);
    void setDelayTime(float seconds);
    void setMix(float newMix);
    float processSample(float input);

private:
    std::vector<float> buffer;
    int writeIndex = 0;
    int delaySamples = 1;
    double sampleRate = 44100.0;
    float mix = 0.4f;
};