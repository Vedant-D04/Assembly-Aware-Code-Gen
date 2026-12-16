#include <iostream>
#include <cmath>
#include <string>

int main() {
    long long N;
    std::cin >> N;

    if (N == 1) {
        std::cout << 1 << std::endl;
        return 0;
    }

    long long min_digits = 10;
    for (long long i = 1; i <= std::sqrt(N); ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = std::to_string(A).size();
            int digits_B = std::to_string(B).size();
            min_digits = std::min(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
