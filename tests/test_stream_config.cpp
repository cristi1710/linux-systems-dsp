#include <iostream>
#include <stdexcept>
#include <cmath>
#include "stream_config.h"

using namespace std;

int main(int argc, char* argv[]) {

    if (argc != 2) {
        return 1;
    }

    bool allPassed = true;

    string path = argv[1];

    // Test 1: Valid configuration
    StreamConfig config = loadStreamConfig(
        path + "/valid_stream.conf"
    );

    if (config.fs == 200.0 &&
        config.sampleCount == 400 &&
        config.queueCapacity == 32 &&
        config.usefulFrequency == 5.0 &&
        config.noiseFrequency == 30.0 &&
        abs(config.noiseAmplitude - 0.3) < 1e-6 &&
        config.cutoffFrequency == 10.0 &&
        config.firWindow == 5) {

        cout << "Configuration test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    // Test 2: Invalid configuration
    try {
        loadStreamConfig(path + "/invalid_stream.conf");
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid configuration test PASSED\n";
    }

    // Test 3: Missing configuration file
    try {
        loadStreamConfig(path + "/missing_stream.conf");
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const runtime_error& e) {
        cout << "Missing configuration test PASSED\n";
    }

    return allPassed ? 0 : 1;
}