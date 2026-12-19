#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <iostream>

#include "timing_stats.h"

TimingStats calculateTimingStats(const vector<double>& values) {
    if (values.empty()) {
        throw invalid_argument("Timing data cannot be empty");
    }

    vector<double> sorted = values;
    sort(sorted.begin(), sorted.end());

    TimingStats stats;

    stats.minValue = sorted.front();
    stats.maxValue = sorted.back();

    double sum = 0.0;

    for (size_t i = 0; i < values.size(); i++) {
        sum += values[i];
    }

    stats.mean = sum / values.size();

    double variance = 0.0;

    for (size_t i = 0; i < values.size(); i++) {
        variance += pow(values[i] - stats.mean, 2);
    }

    stats.stddev = sqrt(variance / values.size());

    stats.p95 = sorted[static_cast<size_t>(
        ceil(0.95 * sorted.size())) - 1];

    stats.p99 = sorted[static_cast<size_t>(
        ceil(0.99 * sorted.size())) - 1];

    return stats;
}

void printTimingStats(
    const char* name,
    const TimingStats& stats,
    ostream& output) {

    output << "\n" << name << " (us)\n";
    output << "Min: " << stats.minValue << "\n";
    output << "Max: " << stats.maxValue << "\n";
    output << "Mean: " << stats.mean << "\n";
    output << "Std dev: " << stats.stddev << "\n";
    output << "P95: " << stats.p95 << "\n";
    output << "P99: " << stats.p99 << "\n";
}