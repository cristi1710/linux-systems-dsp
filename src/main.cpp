#include <iostream>
#include <vector>
#include <fstream>
#include <filesystem>

#include "signal_generator.h"
#include "fir_filter.h"
#include "iir_filter.h"
#include "frequency_response.h"
#include "spectral_analysis.h"

using namespace std;

int main() {

    const double fs = 100.0;
    const double f = 5.0;
    const double noiseFreq = 30.0;
    const double noiseAmpl = 0.3;
    const double fc = 10.0;

    const int sampleCount = 100;

    vector<double> samples;
    vector<double> usefulSignal;
    vector<double> noiseSignal;

    for (int n = 0; n < sampleCount; n++) {

        double s = generateSineSample(n, fs, f);
        double v = noiseAmpl * generateSineSample(n, fs, noiseFreq);

        usefulSignal.push_back(s);
        noiseSignal.push_back(v);
        samples.push_back(s + v);
    }

    // FIR filters
    vector<double> filtered3 = movingAverage(samples, 3);
    vector<double> filtered5 = movingAverage(samples, 5);
    vector<double> filtered7 = movingAverage(samples, 7);

    // IIR filters
    double alpha = calculateIIRAlpha(fs, fc);
    vector<double> filteredIIR = iirLowPass(samples, alpha);

    BiquadCoefficients coeffs = designButterworthLowPass(fs, fc);
    vector<double> filteredIIR2 = applyBiquad(samples, coeffs);

    // Spectral analysis
    auto spectrum_original = computeMagnitudeSpectrum(computeDFT(samples));
    auto spectrum_fir3 = computeMagnitudeSpectrum(computeDFT(filtered3));
    auto spectrum_fir5 = computeMagnitudeSpectrum(computeDFT(filtered5));
    auto spectrum_fir7 = computeMagnitudeSpectrum(computeDFT(filtered7));

    filesystem::create_directories("results");

    ofstream file("results/signals.csv");

    if (!file) {
        cerr << "Error opening signals.csv\n";
        return 1;
    }

    file << "n,time,useful,noise,original,fir3,fir5,fir7,iir,iir2\n";

    for (int n = 0; n < sampleCount; n++) {

        file << n << ","
             << n / fs << ","
             << usefulSignal[n] << ","
             << noiseSignal[n] << ","
             << samples[n] << ","
             << filtered3[n] << ","
             << filtered5[n] << ","
             << filtered7[n] << ","
             << filteredIIR[n] << ","
             << filteredIIR2[n] << "\n";
    }

    file.close();

    ofstream file2("results/frequency_response.csv");

    if (!file2) {
        cerr << "Error opening frequency_response.csv\n";
        return 1;
    }

    file2 << "frequency,fir3,fir5,fir7,iir,iir2\n";

    for (int n = 0; n <= 500; n++) {

        double frequency = n / 10.0;

        file2 << frequency << ","
              << movingAverageGain(3, fs, frequency) << ","
              << movingAverageGain(5, fs, frequency) << ","
              << movingAverageGain(7, fs, frequency) << ","
              << iirLowPassGain(alpha, fs, frequency) << ","
              << biquadGain(coeffs, fs, frequency) << "\n";
    }

    file2.close();

    ofstream file3("results/spectrum.csv");

    if (!file3) {
        cerr << "Error opening spectrum.csv\n";
        return 1;
    }

    file3 << "frequency,original,fir3,fir5,fir7\n";

    for (size_t k = 0; k < spectrum_original.size(); k++) {

        double frequency = k * fs / samples.size();

        file3 << frequency << ","
              << spectrum_original[k] << ","
              << spectrum_fir3[k] << ","
              << spectrum_fir5[k] << ","
              << spectrum_fir7[k] << "\n";
    }

    file3.close();

    cout << "Generated samples: " << samples.size() << "\n";
    cout << "DSP analysis completed successfully\n";
    cout << "Results saved in results/\n";

    return 0;
}