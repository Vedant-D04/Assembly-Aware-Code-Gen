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

    int n;
    while (std::cin >> n) {
        int prime_count = 0;
        for (int i = 2; i <= n; ++i) {
            if (is_prime(i)) ++prime_count;
        }
        int result = prime_count / 2;
        if (n % 2 == 1 && is_prime(n / 2 + 1)) ++result;
        std::cout << result << '\n';
    }

    return 0;
}
