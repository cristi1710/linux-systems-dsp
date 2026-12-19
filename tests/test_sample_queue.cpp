#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>

#include "sample_queue.h"

using namespace std;

int main() {

    bool allPassed = true;

    SampleQueue queue(2);

    Sample sample1;
    sample1.value = 3.0;

    Sample sample2;
    sample2.value = 6.0;

    Sample sample3;
    sample3.value = 9.0;

    bool push1 = queue.tryPush(sample1);
    bool push2 = queue.tryPush(sample2);
    bool push3 = queue.tryPush(sample3);

    if (push1 && push2 && !push3) {
        cout << "Queue capacity test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    queue.close();

    Sample output;

    if (queue.pop(output) && output.value == 3.0 &&
        queue.pop(output) && output.value == 6.0) {

        cout << "FIFO order test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    if (!queue.pop(output) && !queue.tryPush(sample3)) {
        cout << "Closed queue test PASSED\n";
    }
    else {
        cout << "Test FAILED\n";
        allPassed = false;
    }

    // Concurrent producer-consumer test
    SampleQueue concurrentQueue(8);

    vector<int> received;
    thread producerThread([&]() {

        for (int n = 0; n < 1000; n++) {

            Sample sample;
            sample.index = n;

            while (!concurrentQueue.tryPush(sample)) {
                this_thread::yield();
            }
        }

        concurrentQueue.close();
    });

    thread consumerThread([&]() {
        Sample sample;
        while (concurrentQueue.pop(sample)) {
            received.push_back(sample.index);
        }
    });

    producerThread.join();
    consumerThread.join();

    bool concurrentPassed = received.size() == 1000;

    if (concurrentPassed) {
        for (size_t n = 0; n < received.size(); n++) {
            if (received[n] != static_cast<int>(n)) {
                concurrentPassed = false;
            }
        }
    }

    if (concurrentPassed) {
        cout << "Concurrent queue test PASSED\n";
    }
    else {
        cout << "Concurrent queue test FAILED\n";
        allPassed = false;
    }

    return allPassed ? 0 : 1;
}