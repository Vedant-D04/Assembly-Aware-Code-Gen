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
    int n;
    while (std::cin >> n) {
        std::vector<int> primes;
        for (int i = 2; i <= n; ++i) {
            if (is_prime(i)) {
                primes.push_back(i);
            }
        }
        int count = 0;
        int size = primes.size();
        for (int i = 0; i < size / 2; ++i) {
            if (primes[i] + primes[size - 1 - i] == n + 1) {
                ++count;
            }
        }
        std::cout << count << '\n';
    }
    return 0;
}
