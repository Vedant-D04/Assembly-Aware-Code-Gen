#include <iostream>
#include <cmath>

using namespace std;

// Function to calculate the number of digits in a number
int numDigits(long long n) {
    return n == 0 ? 1 : static_cast<int>(log10(n)) + 1;
}

int main() {
    long long n;
    cin >> n;

    // Find the approximate square root of n
    long long a = static_cast<long long>(sqrt(n));
    long long b = n / a;
    
    // Adjust a and b to ensure n = a * b
    while (n % b != 0) {
        --a;
        b = n / a;
    }

    // Calculate the number of digits in a and b
    int b_digits = numDigits(b);
    int c_digits = numDigits(n / b);

    // Output the minimum number of digits
    cout << min(b_digits, c_digits) << '\n';

    return 0;
}
