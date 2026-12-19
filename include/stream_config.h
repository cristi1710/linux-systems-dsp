#pragma once

#include <string>

using namespace std;

struct StreamConfig {
    double fs = 100.0;
    int sampleCount = 200;
    int queueCapacity = 64;
    double usefulFrequency = 5.0;
    double noiseFrequency = 30.0;
    double noiseAmplitude = 0.3;
    double cutoffFrequency = 10.0;
    int firWindow = 3;
};

StreamConfig loadStreamConfig(const string& path);