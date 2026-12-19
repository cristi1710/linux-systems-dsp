#include "stream_config.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cmath>

StreamConfig loadStreamConfig(const string& path) {
    StreamConfig config;

    ifstream file(path);
    if (!file) {
        throw runtime_error("Cannot open configuration file");
    }

    string line;

    while (getline(file, line)) {

        istringstream stream(line);
        string key;

        if (!(stream >> key) || key[0] == '#') {
            continue;
        }

        if (key == "fs") {
            stream >> config.fs;
        }
        else if (key == "sampleCount") {
            stream >> config.sampleCount;
        }
        else if (key == "queueCapacity") {
            stream >> config.queueCapacity;
        }
        else if (key == "usefulFrequency") {
            stream >> config.usefulFrequency;
        }
        else if (key == "noiseFrequency") {
            stream >> config.noiseFrequency;
        }
        else if (key == "noiseAmplitude") {
            stream >> config.noiseAmplitude;
        }
        else if (key == "cutoffFrequency") {
            stream >> config.cutoffFrequency;
        }
        else if (key == "firWindow") {
            stream >> config.firWindow;
        }
        else {
            throw invalid_argument("Unknown parameter: " + key);
        }

        if (!stream) {
            throw invalid_argument("Invalid value for: " + key);
        }

        string extra;

        if (stream >> extra && extra[0] != '#') {
            throw invalid_argument("Unexpected value for: " + key);
        }
    }

    if (!(config.fs >= 1.0 && config.fs <= 100000.0) ||
        config.sampleCount <= 0 ||
        config.queueCapacity <= 0 ||
        config.firWindow <= 0 ||
        !(config.usefulFrequency >= 0 &&
          config.usefulFrequency < config.fs / 2.0) ||
        !(config.noiseFrequency >= 0 &&
          config.noiseFrequency < config.fs / 2.0) ||
        !(config.cutoffFrequency > 0 &&
          config.cutoffFrequency < config.fs / 2.0) ||
        !isfinite(config.noiseAmplitude) ||
        config.noiseAmplitude < 0) {

        throw invalid_argument("Invalid stream configuration");
    }

    return config;
}