#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;
    int result = 0;
    for (long long i = 2; i <= std::sqrt(N); ++i) {
        if (N % i == 0) {
            result++;
            while (N % i == 0) {
                N /= i;
            }
        }
    }
    if (N > 1) {
        result++;
    }
    std::cout << result << std::endl;
    return 0;
}
