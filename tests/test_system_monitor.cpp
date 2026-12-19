#include <iostream>
#include <cmath>
#include "system_monitor.h"

using namespace std;

int main() {

    bool allPassed = true;

    SystemSnapshot before = readSystemSnapshot();
    SystemSnapshot after = readSystemSnapshot();

    if (before.rssKB >= 0 &&
        before.peakRssKB >= 0 &&
        before.threadCount >= 1 &&
        isfinite(before.cpuSeconds) &&
        before.cpuSeconds >= 0.0 &&
        after.cpuSeconds >= before.cpuSeconds) {

        cout << "System monitor test PASSED\n";
    }
    else {
        cout << "System monitor test FAILED\n";
        allPassed = false;
    }

    return allPassed ? 0 : 1;
}