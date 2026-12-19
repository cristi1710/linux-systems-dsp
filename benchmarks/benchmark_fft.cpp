#include <iostream>
#include <vector>
#include <chrono>
#include <complex>

#include "signal_generator.h"
#include "spectral_analysis.h"

using namespace std;
using namespace std::chrono;

int main() {

    vector<int> sizes = {128, 256, 512, 1024, 2048};

    int repetitions = 5;

    for (int N : sizes) {

        vector<double> input;

        for (int n = 0; n < N; n++) {
            input.push_back(generateSineSample(n, N, 5.0));
        }

        double dftTime = 0.0;
        double fftTime = 0.0;
        double maxError = 0.0;

        for (int r = 0; r < repetitions; r++) {

            auto start = steady_clock::now();
            auto dft = computeDFT(input);
            auto end = steady_clock::now();
            dftTime += duration<double, milli>(end - start).count();

            start = steady_clock::now();
            auto fft = computeFFT(input);
            end = steady_clock::now();
            fftTime += duration<double, milli>(end - start).count();

            for (size_t k = 0; k < dft.size(); k++) {
                double error = abs(dft[k] - fft[k]);

                if (error > maxError) {
                    maxError = error;
                }
            }
        }

        dftTime /= repetitions;
        fftTime /= repetitions;

        cout << "N: " << N << "\n";
        cout << "DFT: " << dftTime << " ms\n";
        cout << "FFT: " << fftTime << " ms\n";
        cout << "Speedup: " << dftTime / fftTime << "x\n";
        cout << "Maximum error: " << maxError << "\n\n";
    }

    return 0;
}