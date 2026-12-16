#include <iostream>
#include <cmath>

using namespace std;

int numDigits(long n) {
    if (n == 0) return 1;
    int digits = 0;
    while (n > 0) {
        n /= 10;
        ++digits;
    }
    return digits;
}

int main() {
    long n;
    cin >> n;

    long b = static_cast<long>(sqrt(n));
    long minDigits = 10; // Start with a large number

    for (long i = b; i >= 1; --i) {
        if (n % i == 0) {
            long c = n / i;
            int b_digits = numDigits(b);
            int c_digits = numDigits(c);
            minDigits = min(minDigits, max(b_digits, c_digits));
        }
    }

    cout << minDigits << '\n';
    return 0;
}
