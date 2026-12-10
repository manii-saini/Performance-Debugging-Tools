
#include <iostream>
using namespace std;

int main() {

    int* arr = new int[5];

    for (int i = 0; i < 5; i++) {
        arr[i] = i + 10;
    }

    cout << arr[5] << endl;  // Invalid access

    delete[] arr;

    return 0;
}
