#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long n;
    cin >> n;

    long long min_digits = 1000; // Initialize with a large number
    long long a = sqrt(n);

    for (long long i = a; i >= 1; --i) {
        if (n % i == 0) {
            long long b = i;
            long long c = n / i;
            long long b_digits = 0, c_digits = 0;

            // Calculate digits for b
            for (; b > 0; b /= 10) ++b_digits;
            // Calculate digits for c
            for (; c > 0; c /= 10) ++c_digits;

            // Update min_digits if a smaller value is found
            min_digits = min(min_digits, max(b_digits, c_digits));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
