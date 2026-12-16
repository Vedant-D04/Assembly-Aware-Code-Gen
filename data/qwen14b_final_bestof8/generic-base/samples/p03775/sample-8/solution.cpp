#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    int min_digits = static_cast<int>(std::ceil(std::log10(N + 1)));

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            int digits_i = static_cast<int>(std::ceil(std::log10(i + 1)));
            int digits_j = static_cast<int>(std::ceil(std::log10((N / i) + 1)));
            min_digits = std::min(min_digits, std::max(digits_i, digits_j));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
