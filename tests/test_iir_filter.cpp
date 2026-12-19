#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "iir_filter.h"
#include "frequency_response.h"

using namespace std;

int main() {

    bool allPassed = true;

    vector<double> input = {3, 6, 9};
    vector<double> expected = {0.9, 2.43, 4.401};
    vector<double> output = iirLowPass(input, 0.3);

    if (output.size() == expected.size()) {
        for (size_t i = 0; i < output.size(); i++) {
            if (abs(output[i] - expected[i]) < 1e-6) {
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

    auto output2 = iirLowPass(input, 1.0);

    if (output2 == input) {
        cout << "Alpha = 1 test PASSED\n";
    }
    else {
        cout << "Alpha = 1 test FAILED\n";
        allPassed = false;
    }

    vector<double> input3;

    if (iirLowPass(input3, 0.3).empty()) {
        cout << "Empty input test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    try {
        iirLowPass(input, 0.0);
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid alpha test PASSED\n";
    }

    double alpha = calculateIIRAlpha(100.0, 10.0);

    if (abs(alpha - 0.455887) < 1e-6) {
        cout << "Alpha calculation test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    try {
        calculateIIRAlpha(100.0, 60.0);
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid frequency test PASSED\n";
    }

    if (abs(iirLowPassGain(alpha, 100, 0) - 1.0) < 1e-6 &&
        abs(iirLowPassGain(alpha, 100, 10) - sqrt(0.5)) < 1e-6) {

        cout << "IIR1 frequency response test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    BiquadCoefficients coeffs = designButterworthLowPass(100, 10);

    if (abs(biquadGain(coeffs, 100, 0) - 1.0) < 1e-6 &&
        abs(biquadGain(coeffs, 100, 10) - sqrt(0.5)) < 1e-6 &&
        abs(biquadGain(coeffs, 100, 50)) < 1e-6) {

        cout << "Butterworth frequency response test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    vector<double> impulse = {1, 0, 0};
    vector<double> expectedImpulse = {0.0674553, 0.2120106, 0.2819336};

    auto outputImpulse = applyBiquad(impulse, coeffs);

    if (outputImpulse.size() == expectedImpulse.size()) {
        for (size_t i = 0; i < outputImpulse.size(); i++) {
            if (abs(outputImpulse[i] - expectedImpulse[i]) < 1e-6) {
                cout << "Impulse test PASSED\n";
            }
            else {
                cout << "Impulse test FAILED\n";
                allPassed = false;
            }
        }
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    vector<double> step(100, 1.0);

    auto stepOutput = applyBiquad(step, coeffs);

    if (stepOutput.size() == step.size() &&
        abs(stepOutput.back() - 1.0) < 1e-6) {

        cout << "Steady-state test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }
    
    return allPassed ? 0 : 1;
}