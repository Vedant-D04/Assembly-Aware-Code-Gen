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
        int count = 0;
        for (int i = 2; i <= N / 2; ++i) {
            if (is_prime(i) && is_prime(N + 1 - i)) {
                ++count;
            }
        }
        std::cout << count << '\n';
    }
    return 0;
}
