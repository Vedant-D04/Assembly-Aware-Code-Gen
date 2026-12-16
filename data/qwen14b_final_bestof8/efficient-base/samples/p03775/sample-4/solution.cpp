#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    long long min_digits = 11; // Maximum possible digits for N <= 10^10

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            long long j = N / i;
            int digits_i = (int)log10(i) + 1;
            int digits_j = (int)log10(j) + 1;
            min_digits = min(min_digits, max(digits_i, digits_j));
        }
    }

    cout << min_digits << '\n';

    return 0;
}
