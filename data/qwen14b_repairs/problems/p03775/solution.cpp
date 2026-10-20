#include <iostream>
#include <cmath>
#include <algorithm>

int main() {
    long long N;
    std::cin >> N;

    long long min_digits = 10; // Maximum possible number of digits for any number <= 10^10

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int digits_A = static_cast<int>(std::log10(A)) + 1;
            int digits_B = static_cast<int>(std::log10(B)) + 1;
            min_digits = std::min<long long>(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
