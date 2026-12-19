#include "iir_filter.h"
#include <stdexcept>
#include <cmath>

vector<double> iirLowPass(const vector<double> &input, double alpha)
{

    if (!(alpha > 0.0 && alpha <= 1.0))
    {
        throw invalid_argument("Alpha must be in (0, 1]");
    }

    vector<double> output;
    double previousOutput = 0.0;

    for (size_t n = 0; n < input.size(); n++)
    {
        double y = alpha * input[n] + (1.0 - alpha) * previousOutput;

        output.push_back(y);
        previousOutput = y;
    }

    return output;
}

double calculateIIRAlpha(double fs, double fc)
{

    if (!(fs > 0.0 && fc > 0.0 && fc < fs / 2.0))
    {
        throw invalid_argument("Invalid frequency parameters");
    }

    constexpr double pi = 3.141592653589793;
    double omega = 2.0 * pi * fc / fs;

    double q = 1.0 - cos(omega);
    double alpha = sqrt(pow(q, 2) + 2.0 * q) - q;

    return alpha;
}

BiquadCoefficients designButterworthLowPass(double fs, double fc) {

    if (!(fs > 0.0 && fc > 0.0 && fc < fs / 2.0)) {
        throw invalid_argument("Invalid frequency parameters");
    }

    constexpr double pi = 3.141592653589793;

    // Bilinear transform with frequency prewarping
    double K = tan(pi * fc / fs);
    double norm = 1.0 / (1.0 + sqrt(2.0) * K + K * K);

    BiquadCoefficients coeffs;

    coeffs.b0 = K * K * norm;
    coeffs.b1 = 2.0 * coeffs.b0;
    coeffs.b2 = coeffs.b0;

    coeffs.a1 = 2.0 * (K * K - 1.0) * norm;
    coeffs.a2 = (1.0 - sqrt(2.0) * K + K * K) * norm;

    return coeffs;
}

vector<double> applyBiquad(
    const vector<double>& input,
    const BiquadCoefficients& coeffs) {

    vector<double> output;

    double x1 = 0.0;
    double x2 = 0.0;
    double y1 = 0.0;
    double y2 = 0.0;

    for (size_t n = 0; n < input.size(); n++) {

        double x = input[n];

        double y = coeffs.b0 * x +
                   coeffs.b1 * x1 +
                   coeffs.b2 * x2 -
                   coeffs.a1 * y1 -
                   coeffs.a2 * y2;

        output.push_back(y);

        x2 = x1;
        x1 = x;

        y2 = y1;
        y1 = y;
    }

    return output;
}