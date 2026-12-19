#pragma once

#include <vector>

using namespace std;

vector<double> iirLowPass(const vector<double>& input, double alpha);
double calculateIIRAlpha(double fs, double fc);

struct BiquadCoefficients {
    double b0;
    double b1;
    double b2;
    double a1;
    double a2;
};

BiquadCoefficients designButterworthLowPass(double fs, double fc);

vector<double> applyBiquad(
    const vector<double>& input,
    const BiquadCoefficients& coeffs
);