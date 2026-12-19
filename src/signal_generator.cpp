#include "signal_generator.h"
#include <cmath>
#include <stdexcept>

using namespace std;

double generateSineSample(int n, double fs, double f) {
    if (fs <= 0) {
        throw invalid_argument("Sampling frequency must be positive");
    }
    
    double t = n / fs;
    constexpr double pi = 3.141592653589793;
    
    double x = sin(2*pi*f*t);
    return x;

}