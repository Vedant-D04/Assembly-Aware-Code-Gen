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

int count_prime_pairs(int n) {
    int count = 0;
    for (int i = 1; i <= n / 2; ++i) {
        if (is_prime(i) && is_prime(n + 1 - i)) {
            ++count;
        }
    }
    return count;
}

int main() {
    int n;
    while (std::cin >> n) {
        std::cout << count_prime_pairs(n) << '\n';
    }
    return 0;
}
