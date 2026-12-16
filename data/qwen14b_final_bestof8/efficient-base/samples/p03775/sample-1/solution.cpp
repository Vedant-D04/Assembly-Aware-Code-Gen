#include <iostream>
#include <cmath>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    cin >> N;

    long long min_digits = 10; // Maximum possible digits for numbers <= 10^10

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = static_cast<int>(log10(A)) + 1;
            int digits_B = static_cast<int>(log10(B)) + 1;
            min_digits = min(min_digits, max(digits_A, digits_B));
        }
    }

    cout << min_digits << '\n';
    return 0;
}
