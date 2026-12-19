#pragma once

#include <vector>
#include <iostream>

using namespace std;

struct TimingStats {
    double minValue;
    double maxValue;
    double mean;
    double stddev;
    double p95;
    double p99;
};

TimingStats calculateTimingStats(const vector<double>& values);
void printTimingStats(const char* name, const TimingStats& stats, ostream& output = cout);