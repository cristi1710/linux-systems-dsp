#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <stdexcept>
#include "spectral_analysis.h"

using namespace std;

int main() {

    bool allPassed = true;
    constexpr double pi = 3.141592653589793;

    vector<double> input1 = {1, 0, 0, 0};
    auto output1 = computeDFT(input1);

    if (output1.size() == input1.size()) {
        for (size_t i = 0; i < output1.size(); i++) {
            if (abs(output1[i] - complex<double>(1, 0)) < 1e-6) {
                cout << "Test PASSED\n";
            }
            else {
                cout << "Test FAILED\n";
                allPassed = false;
            }
        }
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    vector<double> input2 = {2, 2, 2, 2};
    auto output2 = computeMagnitudeSpectrum(computeDFT(input2));

    if (output2.size() == 3 &&
        abs(output2[0] - 2.0) < 1e-6 &&
        abs(output2[1]) < 1e-6 &&
        abs(output2[2]) < 1e-6) {

        cout << "DC test PASSED\n";
    }
    else {
        cout << "DC test FAILED\n";
        allPassed = false;
    }

    vector<double> input3;

    for (int n = 0; n < 100; n++) {
        input3.push_back(sin(2.0 * pi * 5.0 * n / 100.0));
    }

    auto output3 = computeMagnitudeSpectrum(computeDFT(input3));

    if (output3.size() == 51 &&
        abs(output3[5] - 1.0) < 1e-6) {

        cout << "Sine amplitude test PASSED\n";
    }
    else {
        cout << "Sine amplitude test FAILED\n";
        allPassed = false;
    }

    vector<double> input4 = {1, -1, 1, -1};
    auto output4 = computeMagnitudeSpectrum(computeDFT(input4));

    if (output4.size() == 3 &&
        abs(output4[2] - 1.0) < 1e-6) {

        cout << "Nyquist test PASSED\n";
    }
    else {
        cout << "Nyquist test FAILED\n";
        allPassed = false;
    }

    vector<double> input5;

    for (int n = 0; n < 5; n++) {
        input5.push_back(sin(2.0 * pi * 2.0 * n / 5.0));
    }

    auto output5 = computeMagnitudeSpectrum(computeDFT(input5));

    if (output5.size() == 3 &&
        abs(output5[2] - 1.0) < 1e-6) {

        cout << "Odd size test PASSED\n";
    }
    else {
        cout << "Odd size test FAILED\n";
        allPassed = false;
    }

    vector<double> input6;

    if (computeDFT(input6).empty() &&
        computeFFT(input6).empty() &&
        computeMagnitudeSpectrum({}).empty()) {

        cout << "Empty input test PASSED\n";
    }
    else {
        cout << "Empty input test FAILED\n";
        allPassed = false;
    }

    vector<double> input7 = {1, 2, 3, 4, 5, 6, 7, 8};

    auto outputDFT = computeDFT(input7);
    auto outputFFT = computeFFT(input7);

    if (outputDFT.size() == input7.size() &&
        outputDFT.size() == outputFFT.size()) {

        for (size_t i = 0; i < outputDFT.size(); i++) {
            if (abs(outputDFT[i] - outputFFT[i]) < 1e-6) {
                cout << "FFT vs DFT test PASSED\n";
            }
            else {
                cout << "FFT vs DFT test FAILED\n";
                allPassed = false;
            }
        }
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    vector<double> input8 = {5};
    auto output8 = computeFFT(input8);

    if (output8.size() == 1 &&
        abs(output8[0] - complex<double>(5, 0)) < 1e-6) {

        cout << "Single sample test PASSED\n";
    }
    else {
        cout << "Single sample test FAILED\n";
        allPassed = false;
    }

    try {
        computeFFT({1, 2, 3});
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid FFT size test PASSED\n";
        cout << "Exception: " << e.what() << "\n";
    }

    return allPassed ? 0 : 1;
}