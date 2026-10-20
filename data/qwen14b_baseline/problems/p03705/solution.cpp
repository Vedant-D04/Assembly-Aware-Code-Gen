#include <iostream>
#include <algorithm>

int main() {
    long long N, A, B;
    std::cin >> N >> A >> B;

    if (B < A) {
        std::cout << 0 << std::endl;
        return 0;
    }

    long long min_sum = N * A;
    long long max_sum = N * B;

    long long different_sums = max_sum - min_sum + 1;

    std::cout << different_sums << std::endl;

    return 0;
}
