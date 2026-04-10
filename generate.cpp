// Name: Dylan Anselmo
// Class (CECS 325-01)
// Project Name: Prog 4 - Threads
// Due Date (04/13/2026)
//
// I certify that this program is my own original work. I did not copy any part of
// this program from any other source including inappropriate AI use. I did not
// share
// this program with anyone. I further certify that I typed each and every line of
// code in this program.

#include <iostream>
#include <fstream>
#include <random>
#include <string>
#include <cstdlib>
#include <cstdint>

using namespace std;

int main(int argc, char* argv[]) {

    cout << "argc = " << argc << "\n";
    for (int i = 0; i < argc; i++) {
        cout << "argv[" << i << "] = " << argv[i] << "\n";
    }

    if (argc != 4) {
        cerr << "ERROR: Usage: generate COUNT MIN MAX\n";
        cerr << "Example: generate 1000000 -100000 100000\n";
        return 1;
    }

    long long count = 0;
    long long minVal = 0;
    long long maxVal = 0;

    try {
        count  = stoll(string(argv[1]));
        minVal = stoll(string(argv[2]));
        maxVal = stoll(string(argv[3]));
    } catch (...) {
        cerr << "ERROR: COUNT, MIN, and MAX must be integers.\n";
        return 1;
    }

    if (count < 0) {
        cerr << "ERROR: COUNT must be >= 0.\n";
        return 1;
    }
    if (minVal > maxVal) {
        cerr << "ERROR: MIN must be <= MAX.\n";
        return 1;
    }

    if (minVal < INT32_MIN || maxVal > INT32_MAX) {
        cerr << "ERROR: MIN/MAX out of 32-bit int range.\n";
        return 1;
    }

    ofstream out("numbers.dat");
    if (!out) {
        cerr << "ERROR: Could not open numbers.dat for writing.\n";
        return 1;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist((int)minVal, (int)maxVal);

    for (long long i = 0; i < count; i++) {
        out << dist(gen) << "\n";
    }

    return 0;
}
