#pragma once

#include <vector>
#include <mutex>
#include <condition_variable>
#include <chrono>

using namespace std;

struct Sample {
    int index = 0;
    double value = 0.0;

    chrono::steady_clock::time_point scheduledTime{};
    chrono::steady_clock::time_point acquiredTime{};
};

class SampleQueue {

public:
    explicit SampleQueue(size_t capacity);

    bool tryPush(const Sample& sample);
    bool pop(Sample& sample);

    void close();

private:
    vector<Sample> buffer;

    size_t readIndex = 0;
    size_t writeIndex = 0;
    size_t count = 0;

    bool closed = false;

    mutex queueMutex;
    condition_variable condition;
};