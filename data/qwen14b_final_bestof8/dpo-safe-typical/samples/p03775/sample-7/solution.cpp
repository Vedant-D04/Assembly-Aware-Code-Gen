#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long n;
    cin >> n;

    long a = static_cast<long>(sqrt(n));
    int min_digits = 10; // Initialize with a high number

    for (long i = 1; i <= a; ++i) {
        if (n % i == 0) {
            long j = n / i;
            int digits_i = static_cast<int>(log10(i)) + 1;
            int digits_j = static_cast<int>(log10(j)) + 1;
            int max_digits = max(digits_i, digits_j);
            if (max_digits < min_digits) {
                min_digits = max_digits;
            }
        }
    }

    cout << min_digits << '\n';
    return 0;
}
