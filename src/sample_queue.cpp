#include "sample_queue.h"
#include <stdexcept>

SampleQueue::SampleQueue(size_t capacity) : buffer(capacity) {

    if (capacity == 0) {
        throw invalid_argument("Queue capacity must be positive");
    }
}

bool SampleQueue::tryPush(const Sample& sample) {
    lock_guard<mutex> lock(queueMutex);

    if (closed || count == buffer.size()) {
        return false;
    }

    buffer[writeIndex] = sample;
    writeIndex = (writeIndex + 1) % buffer.size();

    count++;
    condition.notify_one();

    return true;
}

bool SampleQueue::pop(Sample& sample) {
    unique_lock<mutex> lock(queueMutex);

    condition.wait(lock, [this] {
        return count > 0 || closed;
    });

    // Drain remaining samples before stopping the consumer
    if (count == 0) {
        return false;
    }

    sample = buffer[readIndex];
    readIndex = (readIndex + 1) % buffer.size();

    count--;

    return true;
}

void SampleQueue::close() {

    lock_guard<mutex> lock(queueMutex);

    closed = true;

    condition.notify_all();
}