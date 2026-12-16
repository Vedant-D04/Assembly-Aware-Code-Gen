#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    int min_digits = 10; // Maximum possible digits for N (10^10)
    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            int digits_A = floor(log10(i)) + 1;
            int digits_B = floor(log10(N / i)) + 1;
            min_digits = min(min_digits, max(digits_A, digits_B));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
