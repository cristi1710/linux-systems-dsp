#pragma once

struct SystemSnapshot {

    long rssKB;
    long peakRssKB;
    int threadCount;
    double cpuSeconds;
};

SystemSnapshot readSystemSnapshot();