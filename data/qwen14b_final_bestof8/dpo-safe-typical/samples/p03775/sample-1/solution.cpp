#include <iostream>
#include <cmath>
#include <limits>

using namespace std;

inline int num_digits(long long n) {
    int digits = 0;
    do {
        n /= 10;
        ++digits;
    } while (n > 0);
    return digits;
}

int main() {
    long long n;
    cin >> n;

    long long limit = static_cast<long long>(sqrt(n)) + 1;
    long long min_digits = numeric_limits<int>::max();

    for (long long i = 1; i <= limit; ++i) {
        if (n % i == 0) {
            long long j = n / i;
            int digits_i = num_digits(i);
            int digits_j = num_digits(j);
            int max_digits = max(digits_i, digits_j);
            if (max_digits < min_digits) {
                min_digits = max_digits;
            }
        }
    }

    cout << min_digits << '\n';
    return 0;
}
