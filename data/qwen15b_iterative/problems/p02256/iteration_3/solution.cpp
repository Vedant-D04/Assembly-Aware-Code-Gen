#include <iostream>
using namespace std;

// Function to calculate GCD using Euclidean algorithm
int gcd(int a, int b) {
    // Ensure a >= b
    if (a < b) swap(a, b);

    // Base case: if b is 0, a is the GCD
    if (b == 0)
        return a;

    // Recursive call with b as new dividend and a % b as new divisor
    return gcd(b, a % b);
}

int main() {
    int a, b;
    cin >> a >> b;
    cout << gcd(a, b) << endl;
    return 0;
}
