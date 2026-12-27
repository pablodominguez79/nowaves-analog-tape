#include "Saturation.h"
#include <cmath>

void NowavesSaturation::prepare (double sampleRate) noexcept
{
    // DC blocker at about 10 Hz.
    coeff = static_cast<float> (std::exp (-2.0 * 3.14159265358979 * 10.0 / sampleRate));
    reset();
}

float NowavesSaturation::process (float input, float drive, float tape, float bias) noexcept
{
    const float gain = 1.0f + drive * 7.0f;
    const float offset = bias * tape * 0.12f;
    const float saturated = std::tanh (input * gain + offset) - std::tanh (offset);
    const float blended = saturated * (0.55f + tape * 0.35f) + input * (0.45f - tape * 0.35f);

    // Bias makes the curve asymmetric, so remove the resulting DC.
    const float result = blended - lastIn + coeff * lastOut;
    lastIn = blended;
    lastOut = result;
    return result;
}
