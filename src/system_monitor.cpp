#include "system_monitor.h"

#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <sys/resource.h>

using namespace std;

SystemSnapshot readSystemSnapshot() {
    SystemSnapshot snapshot = {-1, -1, -1, 0.0};

    ifstream file("/proc/self/status");
    if (!file) {
        throw runtime_error("Cannot open /proc/self/status");
    }

    string line;

    while (getline(file, line)) {
        istringstream stream(line);

        string key;
        stream >> key;

        if (key == "VmRSS:") {
            stream >> snapshot.rssKB;
        }
        else if (key == "VmHWM:") {
            stream >> snapshot.peakRssKB;
        }
        else if (key == "Threads:") {
            stream >> snapshot.threadCount;
        }
    }

    if (snapshot.rssKB < 0 ||
        snapshot.peakRssKB < 0 ||
        snapshot.threadCount < 1) {

        throw runtime_error("Missing process information");
    }

    struct rusage usage;

    if (getrusage(RUSAGE_SELF, &usage) != 0) {
        throw runtime_error("Cannot read CPU usage");
    }

    double userTime = usage.ru_utime.tv_sec +
                      usage.ru_utime.tv_usec / 1e6;

    double systemTime = usage.ru_stime.tv_sec +
                        usage.ru_stime.tv_usec / 1e6;

    snapshot.cpuSeconds = userTime + systemTime;

    return snapshot;
}