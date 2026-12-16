#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;

    // Extract digits
    int hundreds = N / 100;
    int units = N % 10;

    // Check if the number is palindromic
    if (hundreds == units) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
