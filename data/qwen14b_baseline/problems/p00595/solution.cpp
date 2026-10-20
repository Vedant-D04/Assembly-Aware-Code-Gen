#include <iostream>
using namespace std;

// Function to compute the greatest common divisor using Euclid's algorithm
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    int a, b;
    // Read pairs of numbers until end of input
    while (cin >> a >> b) {
        // Compute and print the GCD for each pair
        cout << gcd(a, b) << endl;
    }
    return 0;
}
