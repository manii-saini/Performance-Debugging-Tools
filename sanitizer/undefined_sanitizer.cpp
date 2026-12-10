
#include <iostream>
#include <climits>
using namespace std;

int main() {

    int number = INT_MAX;

    cout << "Before: " << number << endl;

    number = number + 1;  // Signed integer overflow

    cout << "After: " << number << endl;

    return 0;
}
