#include <iostream>
#include <vector>
#include <cmath>

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    int N;
    std::vector<int> primes;

    // Precompute primes up to 10000
    for (int i = 2; i <= 10000; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }

    while (std::cin >> N) {
        int count = 0;
        for (int i = 0; i < primes.size(); ++i) {
            if (primes[i] > N) break;
            if (is_prime(N + 1 - primes[i])) {
                ++count;
            }
        }
        std::cout << count << std::endl;
    }

    return 0;
}
