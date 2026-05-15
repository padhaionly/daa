#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

void myFunction() {
    for (int i = 0; i < 100000; i++) {
        // some work
    }
}

int main() {

    auto start = high_resolution_clock::now();

    myFunction();

    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);

    cout << "Execution Time: " << duration.count() << " microseconds" << endl;

    return 0;
}