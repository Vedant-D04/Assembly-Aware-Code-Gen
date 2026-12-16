#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    long long min_digits = 10; // Since N <= 10^10, the maximum number of digits is 11
    for(long long i = 1; i * i <= N; ++i) {
        if(N % i == 0) {
            long long A = i;
            long long B = N / i;
            long long digits_A = static_cast<long long>(log10(A)) + 1;
            long long digits_B = static_cast<long long>(log10(B)) + 1;
            min_digits = std::min(min_digits, std::max(digits_A, digits_B));
        }
    }

    std::cout << min_digits << std::endl;
    return 0;
}
