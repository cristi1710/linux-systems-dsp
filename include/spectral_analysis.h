#pragma once

#include <vector>
#include <complex>

using namespace std;

vector<complex<double>> computeDFT(const vector<double>& input);
vector<double> computeMagnitudeSpectrum(
    const vector<complex<double>>& spectrum);
vector<complex<double>> computeFFT(
    const vector<double>& input);