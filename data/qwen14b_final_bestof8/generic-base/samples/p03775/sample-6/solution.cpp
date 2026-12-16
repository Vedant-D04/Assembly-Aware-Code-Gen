#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    int min_digits = 11; // Maximum possible digits for N <= 10^10
    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            int digits_A = std::to_string(i).size();
            int digits_B = std::to_string(N / i).size();
            min_digits = std::min(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
