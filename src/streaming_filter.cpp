#include "streaming_filter.h"
#include <stdexcept>

StreamingMovingAverage::StreamingMovingAverage(size_t windowSize)
    : buffer(windowSize, 0.0)
{

    if (windowSize == 0)
    {
        throw invalid_argument("Window size must be positive");
    }
}

double StreamingMovingAverage::process(double input)
{

    sum -= buffer[index];
    buffer[index] = input;

    sum += input;
    index = (index + 1) % buffer.size();

    return sum / buffer.size();
}

void StreamingMovingAverage::reset()
{

    for (size_t i = 0; i < buffer.size(); i++)
    {
        buffer[i] = 0.0;
    }

    index = 0;
    sum = 0.0;
}

StreamingBiquad::StreamingBiquad(const BiquadCoefficients& coeffs)
    : coeffs(coeffs) {
}

double StreamingBiquad::process(double input) {
    double y = coeffs.b0 * input +
               coeffs.b1 * x1 +
               coeffs.b2 * x2 -
               coeffs.a1 * y1 -
               coeffs.a2 * y2;

    x2 = x1;
    x1 = input;

    y2 = y1;
    y1 = y;

    return y;
}

void StreamingBiquad::reset() {
    x1 = 0.0;
    x2 = 0.0;
    y1 = 0.0;
    y2 = 0.0;
}