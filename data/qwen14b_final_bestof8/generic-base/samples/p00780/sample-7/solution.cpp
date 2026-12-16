#include <iostream>
#include <vector>
#include <cmath>

std::vector<bool> sieve(int n) {
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= std::sqrt(n); ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    int n;
    const int MAX = 2 << 14; // 2^15
    std::vector<bool> primes = sieve(MAX);

    while (std::cin >> n && n != 0) {
        int count = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (primes[i] && primes[n - i]) {
                ++count;
            }
        }
        std::cout << count << '\n';
    }

    return 0;
}
