#include "frequency_response.h"

#include <vector>
#include <cmath>
#include <iostream>
#include <stdexcept>


using namespace std;

int main()
{
    bool allPassed = true;

    double o1 = movingAverageGain(3, 100, 5);
    double o2 = movingAverageGain(3, 100, 30);
    double o3 = movingAverageGain(1, 100, 5);
    double o4 = movingAverageGain(3, 100, 0);
    vector<double> output = {o1, o2, o3, o4};
    vector<double> expected = {0.967371, 0.127322, 1, 1};

    if(output.size() == expected.size()){
        for (size_t i=0; i<output.size(); i++){
            if(abs(output[i] - expected[i]) > 1e-6){
                cout << "Test " << i + 1 << " FAILED\n";
                allPassed = false;
            }
            else {
                cout << "Test PASSED\n";
            }
        }
    }
    else{
        cout << "Test FAILED\n";
        allPassed = false;
    }

    try{
        movingAverageGain(0, 100, 5);
        cout << "Test FAILED\n";
        allPassed = false;
    }
    catch(invalid_argument& e){
        cout << "Test PASSED\n";
        cout << "Exception: " << e.what() << "\n";
    }

    return allPassed ? 0 : 1;
}