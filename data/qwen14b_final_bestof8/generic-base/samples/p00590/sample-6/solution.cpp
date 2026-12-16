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
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    while (std::cin >> N) {
        std::vector<bool> primes(N + 1, false);
        for (int i = 2; i <= N; ++i) {
            primes[i] = is_prime(i);
        }

        int count = 0;
        for (int i = 1; i <= (N + 1) / 2; ++i) {
            if (primes[i] && primes[N - i + 1]) {
                ++count;
            }
        }

        std::cout << count << '\n';
    }

    return 0;
}
