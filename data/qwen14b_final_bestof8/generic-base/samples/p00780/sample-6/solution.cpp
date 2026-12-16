#include <iostream>
#include <vector>
#include <cmath>

constexpr int MAX_N = 32768;
bool is_prime[MAX_N + 1];

void sieve_of_eratosthenes() {
    std::fill(is_prime, is_prime + MAX_N + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= std::sqrt(MAX_N); ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAX_N; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int count_goldbach_pairs(int n) {
    int count = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (is_prime[i] && is_prime[n - i]) {
            ++count;
        }
    }
    return count;
}

int main() {
    sieve_of_eratosthenes();
    int n;
    while (std::cin >> n && n != 0) {
        std::cout << count_goldbach_pairs(n) << '\n';
    }
    return 0;
}
