#include <iostream>
#include <vector>
#include <cmath>

std::vector<bool> sieve(int n) {
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    while (std::cin >> n && n != 0) {
        if (n == 1) {
            std::cout << "0\n";
            continue;
        }

        std::vector<bool> is_prime = sieve(10000);
        std::vector<int> primes;
        for (int i = 2; i <= 10000; ++i) {
            if (is_prime[i]) {
                primes.push_back(i);
            }
        }

        int count = 0;
        int left = 0, right = 0;
        int current_sum = 0;

        while (right < primes.size()) {
            current_sum += primes[right];
            ++right;

            while (current_sum > n) {
                current_sum -= primes[left];
                ++left;
            }

            if (current_sum == n) {
                ++count;
            }
        }

        std::cout << count << "\n";
    }

    return 0;
}
