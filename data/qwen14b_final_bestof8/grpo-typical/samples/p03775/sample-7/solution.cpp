#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int main() {
    long n;
    cin >> n;

    long a = static_cast<long>(sqrt(n));
    long min_digits = numeric_limits<int>::max();

    for (long i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            long j = n / i;
            int digits_i = 1 + (i ? static_cast<int>(log10(i)) : 0);
            int digits_j = 1 + (j ? static_cast<int>(log10(j)) : 0);
            min_digits = min(min_digits, max(digits_i, digits_j));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
