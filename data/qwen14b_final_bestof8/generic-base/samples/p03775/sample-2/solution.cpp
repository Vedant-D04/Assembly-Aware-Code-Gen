#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    int min_digits = std::ceil(std::log10(N + 1));

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            int digits_A = std::ceil(std::log10(i + 1));
            int digits_B = std::ceil(std::log10(N / i + 1));
            min_digits = std::min(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
