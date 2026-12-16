#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    // Function to count digits
    auto count_digits = [](long long num) -> int {
        return static_cast<int>(std::log10(num)) + 1;
    };

    long long min_digits = INT_MAX;
    for (long long i = 1; i <= std::sqrt(N); ++i) {
        if (N % i == 0) {
            long long j = N / i;
            min_digits = std::min(min_digits, std::max(count_digits(i), count_digits(j)));
        }
    }

    std::cout << min_digits << std::endl;

    return 0;
}
