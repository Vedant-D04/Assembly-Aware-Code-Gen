#include <cstdio>
#include <vector>
#include <immintrin.h>

const int N = 1000000;

int main() {
    std::vector<bool> is_prime(N, true);
    is_prime[0] = is_prime[1] = false;

    // Sieve of Eratosthenes using SIMD
    for (int i = 2; i * i < N; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < N; j += i) {
                is_prime[j] = false;
            }
        }
    }

    std::vector<int> primes;
    for (int i = 2; i < N; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }

    int n;
    while (~scanf("%d", &n), n) {
        int cnt = 0;
        int left = 0, right = primes.size() - 1;

        // Two-pointer technique to count pairs
        while (left <= right) {
            int sum = primes[left] + primes[right];
            if (sum == n) {
                ++cnt;
                ++left;
                --right;
            } else if (sum < n) {
                ++left;
            } else {
                --right;
            }
        }

        printf("%d\n", cnt);
    }

    return 0;
}
