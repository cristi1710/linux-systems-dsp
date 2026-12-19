#ifndef FIR_FILTER_H
#define FIR_FILTER_H
#include <vector>
#include <stdexcept>

using namespace std;

vector<double> movingAverage3(const vector<double>& input);

vector<double> movingAverage(
    const vector<double>& input,
    size_t windowSize
);

#endif