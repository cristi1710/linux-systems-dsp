#include "frequency_response.h"

#include <cmath>
#include <stdexcept>
using namespace std;

double movingAverageGain(size_t windowSize, double fs, double f)
{
    if (windowSize == 0 || fs <= 0.0)
    {
        throw invalid_argument("Invalid filter parameters");
    }

    constexpr double pi = 3.141592653589793;

    double omega = 2.0 * pi * f / fs;

    double realPart = 0.0;
    double imagPart = 0.0;

    for (size_t k = 0; k < windowSize; k++)
    {
        realPart += cos(omega * k);
        imagPart -= sin(omega * k);
    }
    realPart = realPart / windowSize;
    imagPart = imagPart / windowSize;

    return hypot(realPart, imagPart);
}

double iirLowPassGain(double alpha, double fs, double f)
{

    if (!(alpha > 0.0 && alpha <= 1.0 && fs > 0.0))
    {
        throw invalid_argument("Invalid filter parameters");
    }

    constexpr double pi = 3.141592653589793;

    double omega = 2.0 * pi * f / fs;

    double realPart = 1.0 - (1.0 - alpha) * cos(omega);
    double imagPart = (1.0 - alpha) * sin(omega);

    return alpha / sqrt(realPart * realPart +
                        imagPart * imagPart);
}

double biquadGain(const BiquadCoefficients& coeffs,double fs,double f) {

    if (!(fs > 0.0)) {
        throw invalid_argument("Invalid sampling frequency");
    }

    constexpr double pi = 3.141592653589793;

    double omega = 2.0 * pi * f / fs;

    double numReal = coeffs.b0 +
                     coeffs.b1 * cos(omega) +
                     coeffs.b2 * cos(2.0 * omega);

    double numImag = -coeffs.b1 * sin(omega) -
                      coeffs.b2 * sin(2.0 * omega);

    double denReal = 1.0 +
                     coeffs.a1 * cos(omega) +
                     coeffs.a2 * cos(2.0 * omega);

    double denImag = -coeffs.a1 * sin(omega) -
                      coeffs.a2 * sin(2.0 * omega);

    double numerator = sqrt(numReal * numReal + numImag * numImag);
    double denominator = sqrt(denReal * denReal + denImag * denImag);

    return numerator / denominator;
}