#pragma once

#include <vector>
#include <cstddef>
#include "iir_filter.h"

using namespace std;

class StreamingMovingAverage {

public:
    explicit StreamingMovingAverage(size_t windowSize);
    double process(double input);
    void reset();

private:
    vector<double> buffer;
    size_t index = 0;
    double sum = 0.0;
};

class StreamingBiquad {

public:
    explicit StreamingBiquad(const BiquadCoefficients& coeffs);
    double process(double input);
    void reset();

private:
    BiquadCoefficients coeffs;

    double x1 = 0.0;
    double x2 = 0.0;
    double y1 = 0.0;
    double y2 = 0.0;
};