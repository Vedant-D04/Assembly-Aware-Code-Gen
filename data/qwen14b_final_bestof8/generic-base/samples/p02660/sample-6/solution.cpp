#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    int result = 0;
    for (long long p = 2; p * p <= N; ++p) {
        if (N % p == 0) {
            ++result;
            while (N % p == 0) {
                N /= p;
            }
        }
    }
    if (N > 1) {
        ++result;
    }

    std::cout << result << std::endl;
    return 0;
}
