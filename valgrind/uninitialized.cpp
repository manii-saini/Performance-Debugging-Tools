
#include <iostream>
using namespace std;

int main() {

    int x;  // Uninitialized variable

    if (x > 10) {
        cout << "Greater than 10" << endl;
    }
    else {
        cout << "Less than or equal to 10" << endl;
    }

    return 0;
}
