#include <iostream>
using namespace std;

// Function to compute the greatest common divisor using the Euclidean algorithm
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
    // Read input values
    cin >> a >> b;
    
    // Compute and print the greatest common divisor
    cout << gcd(a, b) << endl;
    
    return 0;
}
