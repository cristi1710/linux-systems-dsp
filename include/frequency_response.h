#pragma once
#include "iir_filter.h"

#include <cstddef>
using namespace std;

double movingAverageGain(size_t windowSize, double fs, double f);
double iirLowPassGain(double alpha, double fs, double f);
double biquadGain(const BiquadCoefficients& coeffs,double fs,double f);