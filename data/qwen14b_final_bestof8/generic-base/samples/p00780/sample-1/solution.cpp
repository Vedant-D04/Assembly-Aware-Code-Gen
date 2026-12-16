#include <iostream>
#include <vector>

const int MAXN = 32768;
std::vector<bool> is_prime(MAXN, true);

void sieve_of_eratosthenes() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i < MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    sieve_of_eratosthenes();

    int n;
    while (std::cin >> n && n != 0) {
        int count = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (is_prime[i] && is_prime[n - i]) {
                ++count;
            }
        }
        std::cout << count << '\n';
    }

    return 0;
}
