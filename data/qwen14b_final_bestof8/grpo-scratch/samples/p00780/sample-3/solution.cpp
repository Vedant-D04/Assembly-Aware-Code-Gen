#include <iostream>
#include <vector>

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int countPrimePairs(int n) {
    int count = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (isPrime(i) && isPrime(n - i)) {
            ++count;
        }
    }
    return count;
}

int main() {
    int n;
    while (std::cin >> n) {
        if (n == 0) break;
        std::cout << countPrimePairs(n) << std::endl;
    }
    return 0;
}
