#include <iostream>
#include <vector>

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
    std::vector<bool> primes(215 * 2 + 1, false);
    for (int i = 2; i <= 215 * 2; ++i) {
        primes[i] = is_prime(i);
    }

    int n;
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
