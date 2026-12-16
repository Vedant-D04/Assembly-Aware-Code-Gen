#include <iostream>
#include <vector>

int main() {
    long long D;
    std::cin >> D;

    int count = 0;
    for (long long N = 1; N <= 1000000000 - D; ++N) {
        long long M = N;
        long long revN = 0;
        while (M > 0) {
            revN = revN * 10 + M % 10;
            M /= 10;
        }
        if (revN == N + D) {
            ++count;
        }
    }

    std::cout << count << std::endl;
    return 0;
}
