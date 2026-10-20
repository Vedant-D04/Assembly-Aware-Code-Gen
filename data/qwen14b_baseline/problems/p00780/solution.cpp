#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

// Function to count the number of prime pairs for a given even number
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
