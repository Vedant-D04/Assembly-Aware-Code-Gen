#include <iostream>
#include <cmath>
#include <algorithm>

int count_digits(long long num) {
    return std::to_string(num).length();
}

int main() {
    long long N;
    std::cin >> N;

    int min_digits = 10; // Maximum possible number of digits for any number <= 10^10

    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            long long A = i;
            long long B = N / i;
            int F_AB = std::max(count_digits(A), count_digits(B));
            min_digits = std::min(min_digits, F_AB);
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
