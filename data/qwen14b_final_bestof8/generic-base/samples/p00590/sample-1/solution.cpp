#include <iostream>
#include <vector>

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    while (std::cin >> n) {
        std::vector<int> primes;
        for (int i = 2; i <= n; ++i) {
            if (is_prime(i)) {
                primes.push_back(i);
            }
        }

        int pairs = 0;
        int size = primes.size();
        for (int i = 0; i < size / 2; ++i) {
            if (primes[i] + primes[size - 1 - i] == n + 1) {
                ++pairs;
            }
        }

        std::cout << pairs << '\n';
    }

    return 0;
}
