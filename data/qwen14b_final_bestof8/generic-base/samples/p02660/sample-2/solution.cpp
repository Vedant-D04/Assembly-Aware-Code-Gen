#include <iostream>
#include <cmath>

long long maxOperations(long long N) {
    int count = 0;
    for (int p = 2; p <= std::sqrt(N); ++p) {
        if (N % p == 0) {
            int e = 0;
            while (N % p == 0) {
                N /= p;
                ++e;
            }
            ++count;
        }
    }
    if (N > 1) {
        ++count;
    }
    return count;
}

int main() {
    long long N;
    std::cin >> N;
    std::cout << maxOperations(N) << std::endl;
    return 0;
}
