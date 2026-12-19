#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <fstream>
#include <functional>

#include "sample_queue.h"
#include "signal_generator.h"
#include "streaming_filter.h"
#include "timing_stats.h"
#include "system_monitor.h"
#include "stream_config.h"

using namespace std;
using namespace std::chrono;

struct ProcessedSample {

    int index;
    double original;
    double fir;
    double iir;

    double latenessUs;
    double handoffUs;
    double executionUs;
    double latencyUs;

    bool deadlineMiss;
};

void producer(SampleQueue& queue,
              const StreamConfig& config,
              steady_clock::duration period,
              int& droppedSamples) {

    auto nextRelease = steady_clock::now() + period;
    for (int n = 0; n < config.sampleCount; n++) {

        this_thread::sleep_until(nextRelease);
        Sample sample;

        sample.index = n;
        sample.scheduledTime = nextRelease;
        sample.acquiredTime = steady_clock::now();

        sample.value = generateSineSample(
                   n, config.fs, config.usefulFrequency
               ) +
               config.noiseAmplitude * generateSineSample(
                   n, config.fs, config.noiseFrequency
               );

        if (!queue.tryPush(sample)) {
            droppedSamples++;
        }

        // Use absolute release times to avoid cumulative drift
        nextRelease += period;
    }

    queue.close();
}

void consumer(SampleQueue& queue,
              const StreamConfig& config,
              steady_clock::duration period,
              vector<ProcessedSample>& results) {

    StreamingMovingAverage fir(config.firWindow);

    BiquadCoefficients coeffs = designButterworthLowPass(
        config.fs, config.cutoffFrequency);

    StreamingBiquad iir(coeffs);
        Sample sample;

    while (queue.pop(sample)) {

        auto start = steady_clock::now();

        double yFIR = fir.process(sample.value);
        double yIIR = iir.process(sample.value);

        auto end = steady_clock::now();

        ProcessedSample result;

        result.index = sample.index;
        result.original = sample.value;
        result.fir = yFIR;
        result.iir = yIIR;

        result.latenessUs = duration<double, micro>(
            sample.acquiredTime - sample.scheduledTime).count();

        result.handoffUs = duration<double, micro>(
            start - sample.acquiredTime).count();

        result.executionUs = duration<double, micro>(
            end - start).count();

        result.latencyUs = duration<double, micro>(
            end - sample.acquiredTime).count();

        // Check if processing finished before the next scheduled release
        result.deadlineMiss =
            end > sample.scheduledTime + period;

        results.push_back(result);
    }
}

int main(int argc, char* argv[]) {

    StreamConfig config;

    try {
        config = loadStreamConfig(
            argc > 1 ? argv[1] : "config/stream.conf"
        );
    }
    catch (const exception& e) {
        cerr << "Configuration error: " << e.what() << "\n";
        return 1;
    }

    string outputPrefix = argc > 2 ? argv[2] : "results/threaded_stream";

    double fs = config.fs;
    int sampleCount = config.sampleCount;

    auto period = duration_cast<steady_clock::duration>(
        duration<double>(1.0 / fs)
    );

    SampleQueue queue(config.queueCapacity);

    vector<ProcessedSample> results;
    results.reserve(sampleCount);

    int droppedSamples = 0;

    SystemSnapshot before = readSystemSnapshot();

    auto wallStart = steady_clock::now();

    thread consumerThread(
        consumer, ref(queue), cref(config), period, ref(results)
    );

    thread producerThread(
        producer, ref(queue), cref(config), period, ref(droppedSamples)
    );

    producerThread.join();
    consumerThread.join();

    auto wallEnd = steady_clock::now();

    SystemSnapshot after = readSystemSnapshot();

    double wallSeconds =
        duration<double>(wallEnd - wallStart).count();

    double cpuUsage =
        100.0 * (after.cpuSeconds - before.cpuSeconds) / wallSeconds;

    cout << "\nSystem resources:\n";
    cout << "CPU usage: " << cpuUsage << "%\n";
    cout << "Initial RSS: " << before.rssKB << " kB\n";
    cout << "Final RSS: " << after.rssKB << " kB\n";
    cout << "Peak RSS: " << after.peakRssKB << " kB\n";
    cout << "Final threads: " << after.threadCount << "\n";

    int deadlineMisses = 0;

    for (size_t n = 0; n < results.size(); n++) {
        if (results[n].deadlineMiss) {
            deadlineMisses++;
        }
    }

    cout << "Generated samples: " << sampleCount << "\n";
    cout << "Processed samples: " << results.size() << "\n";
    cout << "Dropped samples: " << droppedSamples << "\n";
    cout << "Deadline misses: " << deadlineMisses << "\n";

    ofstream file(outputPrefix + ".csv");

    if (!file) {
        cerr << "Error opening CSV file\n";
        return 1;
    }

    file << "n,time,original,fir,iir,lateness_us,"
         << "handoff_us,execution_us,latency_us,deadline_missed\n";

    for (size_t n = 0; n < results.size(); n++) {

        file << results[n].index << ","
             << results[n].index / fs << ","
             << results[n].original << ","
             << results[n].fir << ","
             << results[n].iir << ","
             << results[n].latenessUs << ","
             << results[n].handoffUs << ","
             << results[n].executionUs << ","
             << results[n].latencyUs << ","
             << results[n].deadlineMiss << "\n";
    }

    file.close();

    vector<double> lateness;
    vector<double> handoff;
    vector<double> execution;
    vector<double> latency;
    vector<double> jitter;

    for (size_t n = 0; n < results.size(); n++) {

        lateness.push_back(results[n].latenessUs);
        handoff.push_back(results[n].handoffUs);
        execution.push_back(results[n].executionUs);
        latency.push_back(results[n].latencyUs);

        if (n > 0 &&
            results[n].index == results[n - 1].index + 1) {

            jitter.push_back(results[n].latenessUs -
                            results[n - 1].latenessUs);
        }
    }

    if (!results.empty()) {
        printTimingStats("Scheduling lateness", calculateTimingStats(lateness));
        printTimingStats("Handoff time", calculateTimingStats(handoff));
        printTimingStats("Execution time", calculateTimingStats(execution));
        printTimingStats("End-to-end latency", calculateTimingStats(latency));
    }

    if (!jitter.empty()) {
        printTimingStats("Period jitter", calculateTimingStats(jitter));
    }

    ofstream log(outputPrefix + ".txt");

    if (!log) {
        cerr << "Error opening log file\n";
        return 1;
    }

    log << "Linux DSP Benchmark\n\n";

    log << "Sampling frequency: " << config.fs << " Hz\n";
    log << "Cutoff frequency: " << config.cutoffFrequency << " Hz\n";
    log << "Useful frequency: " << config.usefulFrequency << " Hz\n";
    log << "Noise frequency: " << config.noiseFrequency << " Hz\n";
    log << "Noise amplitude: " << config.noiseAmplitude << "\n";
    log << "FIR window: " << config.firWindow << "\n";
    log << "Queue capacity: " << config.queueCapacity << "\n";

    log << "\nGenerated samples: " << sampleCount << "\n";
    log << "Processed samples: " << results.size() << "\n";
    log << "Dropped samples: " << droppedSamples << "\n";
    log << "Deadline misses: " << deadlineMisses << "\n";

    log << "\nWall time: " << wallSeconds << " s\n";
    log << "CPU usage: " << cpuUsage << "%\n";
    log << "Initial RSS: " << before.rssKB << " kB\n";
    log << "Final RSS: " << after.rssKB << " kB\n";
    log << "Peak RSS: " << after.peakRssKB << " kB\n";

    if (!results.empty()) {
        printTimingStats("Scheduling lateness",
                        calculateTimingStats(lateness), log);

        printTimingStats("Handoff time",
                        calculateTimingStats(handoff), log);

        printTimingStats("Execution time",
                        calculateTimingStats(execution), log);

        printTimingStats("End-to-end latency",
                        calculateTimingStats(latency), log);
    }

    if (!jitter.empty()) {
        printTimingStats("Period jitter",
                        calculateTimingStats(jitter), log);
    }

    log.close();

    return 0;
}