#include "spectral_analysis.h"

#include <cmath>
#include <stdexcept>
#include <utility>

vector<complex<double>> computeDFT(const std::vector<double>& input){
    const size_t N = input.size();
    vector<complex<double>> output(N);

    constexpr double pi = 3.141592653589793;

    for (size_t k = 0; k < N; k++) {
        complex<double> sum(0.0, 0.0);
            for (size_t n = 0; n < N; n++) {

            double angle = -2.0 * pi * k * n / N;

            complex<double> exponential(
                cos(angle),
                sin(angle)
            );

            sum += input[n] * exponential;
        }

        output[k] = sum;
    }

    return output;
}

vector<double> computeMagnitudeSpectrum(const vector<complex<double>>& spectrum){
    const size_t N = spectrum.size();

    if (N == 0) {
        return {};
    }

    vector<double> magnitude(N / 2 + 1);

    for (size_t k = 0; k <= N / 2; k++) {

        magnitude[k] = abs(spectrum[k]) / N;

        if (k != 0 && !(N % 2 == 0 && k == N / 2)){
            magnitude[k] = magnitude[k] * 2;
        }
    }

    return magnitude;
}

vector<complex<double>> computeFFT(const vector<double>& input) {

    const size_t N = input.size();

    if (N == 0) {
        return {};
    }

    if ((N & (N - 1)) != 0) {
        throw invalid_argument("FFT size must be a power of two");
    }

    if (N == 1) {
        return {complex<double>(input[0], 0.0)};
    }

    vector<double> even;
    vector<double> odd;

    for (size_t n = 0; n < N; n += 2) {
        even.push_back(input[n]);
        odd.push_back(input[n + 1]);
    }

    auto E = computeFFT(even);
    auto O = computeFFT(odd);

    vector<complex<double>> output(N);

    constexpr double pi = 3.141592653589793;

    // Combine the smaller transforms using radix-2 butterflies
    for (size_t k = 0; k < N / 2; k++) {

        double angle = -2.0 * pi * k / N;

        complex<double> w(cos(angle), sin(angle));

        output[k] = E[k] + w * O[k];
        output[k + N / 2] = E[k] - w * O[k];
    }

    return output;
}