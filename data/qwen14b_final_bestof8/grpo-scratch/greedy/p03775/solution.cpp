#include <iostream>
#include <cmath>
#include <string>

int main() {
    long long N;
    std::cin >> N;

    long long min_digits = 10; // Since N <= 10^10, the maximum number of digits is 11

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = std::to_string(A).length();
            int digits_B = std::to_string(B).length();
            min_digits = std::min(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
