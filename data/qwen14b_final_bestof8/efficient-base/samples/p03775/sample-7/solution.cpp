#include <iostream>
#include <cmath>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long N;
    std::cin >> N;

    int min_digits = 11; // Since N <= 10^10, max number of digits is 11

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            int digits_i = static_cast<int>(std::log10(i)) + 1;
            int digits_N_over_i = static_cast<int>(std::log10(N / i)) + 1;
            min_digits = std::min(min_digits, std::max(digits_i, digits_N_over_i));
        }
    }

    std::cout << min_digits << '\n';
    return 0;
}
