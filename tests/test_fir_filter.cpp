#include <iostream>
#include <vector>
#include <cmath>
#include "fir_filter.h"
#include "frequency_response.h"

using namespace std;

int main() {

    vector<double> input = {3.0, 6.0, 9.0};
    vector<double> expected = {1.0, 3.0, 6.0};
    vector<double> output = movingAverage3(input);

    vector<double> input2 = {6, 6, 6, 6, 6};
    vector<double> expected2 = {2, 4, 6, 6, 6};
    vector<double> output2 = movingAverage3(input2);

    vector<double> input3 = {};
    vector<double> output3 = movingAverage3(input3);

    bool allPassed = true;

    if (output.size() == expected.size()){
        for(size_t i=0; i < output.size(); i++){
            if(abs(output[i] - expected[i]) > 1e-6){
                cout << "Test FAILED" << "\n";
                allPassed = false;
            }
            else{
                cout << "Test PASSED" << "\n";
            }
        }
    }
    else{
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }
    
    if (output2.size() == expected2.size()){
        for(size_t i=0; i < output2.size(); i++){
            if(abs(output2[i] - expected2[i]) > 1e-6){
                cout << "Test FAILED" << "\n";
                allPassed = false;
            }
            else{
                cout << "Test PASSED" << "\n";
            }
        }
    }
    else{
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }

    if(output3.empty()){
        cout << "Test PASSED" << "\n";
    }
    else{
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }

    vector<double> input4 = {2, 4, 6, 8};
    vector<double> expected4 = {0.4, 1.2, 2.4, 4.0};
    vector<double> output4 = movingAverage(input4, 5);

    if (output4.size() == expected4.size()){
        for(size_t i=0; i < output4.size(); i++){
            if(abs(output4[i] - expected4[i]) > 1e-6){
                cout << "Test FAILED" << "\n";
                allPassed = false;
            }
            else{
                cout << "Test PASSED" << "\n";
            }
        }
    }
    else{
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }

    vector<double> input5 = {3, 6, 9, 12, 15};
    vector<double> outputFixed = movingAverage3(input5);
    vector<double> outputGeneral = movingAverage(input5, 3);

    if (outputFixed.size() == outputGeneral.size()){
        for(size_t i=0; i < outputFixed.size(); i++){
            if(abs(outputFixed[i] - outputGeneral[i]) > 1e-6){
                cout << "Test FAILED" << "\n";
                allPassed = false;
            }
            else{
                cout << "Test PASSED" << "\n";
            }
        }
    }
    else{
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }

    try {
        movingAverage(input5, 0);
        cout << "Test FAILED" << "\n";
        allPassed = false;
    }
    catch (const invalid_argument& e) {
        cout << "Invalid window test PASSED\n";
        cout << "Exception: " << e.what() << "\n";
    }

    return allPassed ? 0 : 1;
}