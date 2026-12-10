
#include <iostream>
#include <vector>
using namespace std;

void calculate() {
    long long sum = 0;

    for (int i = 0; i < 100000000; i++) {
        sum += i;
    }

    cout << "Calculation completed: " << sum << endl;
}

void processData() {
    vector<int> data(1000000);

    for (int i = 0; i < 1000000; i++) {
        data[i] = i;
    }

    calculate();

    cout << "Data processing completed" << endl;
}

int main() {

    cout << "Program started" << endl;

    processData();

    cout << "Program finished" << endl;

    return 0;
}
