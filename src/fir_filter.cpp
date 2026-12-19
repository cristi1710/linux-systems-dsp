#include "fir_filter.h"
using namespace std;

vector<double> movingAverage3(const vector<double>& input) {

    vector<double> output;

    for (size_t n = 0; n < input.size(); n++) {
        double sum = input[n];

        if (n >= 1){
            sum += input[n-1];
        }
        
        if (n >= 2){
            sum += input[n-2];
        }

        output.push_back(sum / 3.0);
    }

    return output;
}

// Zero padding for samples before the start of the signal
vector<double> movingAverage(const vector<double>& input,
    size_t windowSize) {
    if (windowSize == 0){
        throw invalid_argument("Window size must be positive");
    }

    vector<double> output;

    for (size_t n = 0; n < input.size(); n++){
        double sum = 0.0;
        for (size_t k = 0;k < windowSize; k++){
            if (k <= n){
                sum += input[n - k];
            }
        }
        output.push_back(sum/windowSize);
    }

    return output;
}