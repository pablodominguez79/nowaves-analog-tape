#pragma once

// One instance per channel.
class NowavesSaturation
{
public:
    void prepare (double sampleRate) noexcept;
    void reset() noexcept { lastIn = lastOut = 0.0f; }
    float process (float input, float drive, float tape, float bias) noexcept;

private:
    float coeff = 0.999f, lastIn = 0.0f, lastOut = 0.0f;
};
