#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "streaming_filter.h"
#include "fir_filter.h"

using namespace std;

int main() {

    bool allPassed = true;

    // Test 1: Streaming vs batch processing
    vector<double> input = {3, 6, 9, 12, 15, -3, 0, 9};

    vector<double> expected = movingAverage(input, 3);

    StreamingMovingAverage filter(3);

    for (size_t n = 0; n < input.size(); n++) {

        double output = filter.process(input[n]);

        if (abs(output - expected[n]) < 1e-6) {
            cout << "Test PASSED\n";
        }
        else {
            cout << "Test FAILED\n";
            allPassed = false;
        }
    }

    // Test 2: Reset filter
    filter.reset();

    if (abs(filter.process(3.0) - 1.0) < 1e-6) {
        cout << "Reset test PASSED\n";
    }
    else {
        cout << "Reset test FAILED\n";
        allPassed = false;
    }

    // Test 3: Window size = 1
    StreamingMovingAverage filter2(1);

    if (abs(filter2.process(5.0) - 5.0) < 1e-6) {
        cout << "Window size 1 test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    // Test 4: Invalid window size
    try {
        StreamingMovingAverage filter3(0);
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid window test PASSED\n";
    }

    // Test 5: Streaming biquad vs batch
    BiquadCoefficients coeffs = designButterworthLowPass(100, 10);

    vector<double> expectedIIR = applyBiquad(input, coeffs);
    StreamingBiquad biquad(coeffs);

    for (size_t n = 0; n < input.size(); n++) {
        double output = biquad.process(input[n]);

        if (abs(output - expectedIIR[n]) < 1e-6) {
            cout << "Streaming biquad test PASSED\n";
        }
        else {
            cout << "Streaming biquad test FAILED\n";
            allPassed = false;
        }
    }

    // Test 6: Biquad reset
    biquad.reset();

    if (abs(biquad.process(input[0]) - expectedIIR[0]) < 1e-6) {
        cout << "Biquad reset test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    return allPassed ? 0 : 1;
}