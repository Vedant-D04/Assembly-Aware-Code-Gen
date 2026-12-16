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

int main() {
    std::vector<int> primes;
    // Generate all prime numbers up to 2^15 - 1 = 32767
    for (int i = 2; i <= 32767; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }

    int n;
    while (std::cin >> n) {
        if (n == 0) break;
        int count = 0;
        for (size_t i = 0; primes[i] <= n / 2; ++i) {
            if (isPrime(n - primes[i])) {
                ++count;
            }
        }
        std::cout << count << std::endl;
    }

    return 0;
}
