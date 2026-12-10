
#include <iostream>
using namespace std;

int main() {

    int* ptr = new int(100);

    cout << "Value: " << *ptr << endl;

    // Missing delete ptr
    // This creates a memory leak.

    return 0;
}
