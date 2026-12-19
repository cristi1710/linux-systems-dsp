#include <iostream>
#include <cmath>
#include <stdexcept>
#include "signal_generator.h"

using namespace std;

int main() {
    int n[3] = {5, 10, 15};
    double expected[3] = {1.0, 0.0, -1.0};
    bool allPassed = true;
    for (int i=0;i<3;i++){
        double x = generateSineSample(n[i], 100.0, 5.0);

        if (abs(x - expected[i]) < 1e-6){
            cout << "Test PASSED" << "\n";
        }
        else {
            cout << "Test FAILED" << "\n";
            allPassed = false;
        }
    }
    try{
        generateSineSample(5, 0.0, 5.0);
        cout << "Invalid fs test FAILED\n";
        allPassed = false;
    }
    catch(const invalid_argument& e){
        cout << "Invalid fs test PASSED\n";
        cout << "Exception: " << e.what() << "\n";
    }
    
    return allPassed ? 0 : 1;
    
}