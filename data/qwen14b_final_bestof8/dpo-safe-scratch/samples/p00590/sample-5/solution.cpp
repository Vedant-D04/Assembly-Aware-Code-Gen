#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= std::sqrt(num); i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    while (std::cin >> N) {
        int count = 0;
        for (int i = 1; i <= N / 2; ++i) {
            if (is_prime(i) && is_prime(N - i + 1)) {
                ++count;
            }
        }
        std::cout << count << std::endl;
    }

    return 0;
}
