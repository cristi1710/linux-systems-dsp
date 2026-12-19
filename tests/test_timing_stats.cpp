#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "timing_stats.h"

using namespace std;

int main() {
    bool allPassed = true;

    vector<double> input = {1, 2, 3, 4, 5};
    TimingStats stats = calculateTimingStats(input);

    if (stats.minValue == 1.0 &&
        stats.maxValue == 5.0 &&
        abs(stats.mean - 3.0) < 1e-6 &&
        abs(stats.stddev - sqrt(2.0)) < 1e-6) {

        cout << "Statistics test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    vector<double> input2;

    for (int i = 1; i <= 100; i++) {
        input2.push_back(i);
    }

    TimingStats stats2 = calculateTimingStats(input2);

    if (stats2.p95 == 95 && stats2.p99 == 99) {
        cout << "Percentile test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    try {
        calculateTimingStats({});
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Empty input test PASSED\n";
    }

    return allPassed ? 0 : 1;
}