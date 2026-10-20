#include <iostream>
#include <vector>
#include <cmath>

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

std::pair<int, int> findMaxTwinPrime(int n) {
    std::pair<int, int> maxTwinPrime = {0, 0};
    for (int i = n; i >= 2; --i) {
        if (isPrime(i) && isPrime(i - 2)) {
            maxTwinPrime = {i - 2, i};
            break;
        }
    }
    return maxTwinPrime;
}

int main() {
    int n;
    while (std::cin >> n) {
        if (n == 0) break;
        auto [p, q] = findMaxTwinPrime(n);
        std::cout << p << " " << q << std::endl;
    }
    return 0;
}
