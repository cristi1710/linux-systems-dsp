#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <fstream>

#include "signal_generator.h"
#include "streaming_filter.h"
#include "timing_stats.h"

using namespace std;
using namespace std::chrono;

int main() {
    double fs = 100.0;
    int sampleCount = 200;

    auto period = milliseconds(10);

    StreamingMovingAverage fir(3);

    BiquadCoefficients coeffs = designButterworthLowPass(fs, 10.0);
    StreamingBiquad iir(coeffs);

    vector<double> samples(sampleCount);
    vector<double> filteredFIR(sampleCount);
    vector<double> filteredIIR(sampleCount);
    vector<double> lateness(sampleCount);
    vector<double> executionTime(sampleCount);

    int deadlineMisses = 0;
    auto nextRelease = steady_clock::now() + period;

    for (int n = 0; n < sampleCount; n++) {

        // Wait until scheduled execution time
        this_thread::sleep_until(nextRelease);
        auto start = steady_clock::now();

        double x = generateSineSample(n, fs, 5.0) +
                   0.3 * generateSineSample(n, fs, 30.0);

        double yFIR = fir.process(x);
        double yIIR = iir.process(x);

        auto end = steady_clock::now();

        samples[n] = x;
        filteredFIR[n] = yFIR;
        filteredIIR[n] = yIIR;

        lateness[n] =
            duration<double, micro>(start - nextRelease).count();

        executionTime[n] =
            duration<double, micro>(end - start).count();

        if (end > nextRelease + period) {
            deadlineMisses++;
        }

        nextRelease += period;
    }

    cout << "Processed samples: " << sampleCount << "\n";
    cout << "Deadline misses: " << deadlineMisses << "\n";

    ofstream file("results/periodic_stream.csv");

    if (!file) {
        cerr << "Error opening CSV file\n";
        return 1;
    }

    file << "n,time,original,fir,iir,lateness_us,execution_us\n";

    for (int n = 0; n < sampleCount; n++) {

        file << n << ","
             << n / fs << ","
             << samples[n] << ","
             << filteredFIR[n] << ","
             << filteredIIR[n] << ","
             << lateness[n] << ","
             << executionTime[n] << "\n";
    }

    file.close();

    vector<double> jitter;

    for (size_t n = 1; n < lateness.size(); n++) {
        jitter.push_back(lateness[n] - lateness[n - 1]);
    }

    TimingStats latenessStats = calculateTimingStats(lateness);
    TimingStats executionStats = calculateTimingStats(executionTime);
    TimingStats jitterStats = calculateTimingStats(jitter);

    printTimingStats("Scheduling lateness", latenessStats);
    printTimingStats("Execution time", executionStats);
    printTimingStats("Period jitter", jitterStats);

    return 0;
}