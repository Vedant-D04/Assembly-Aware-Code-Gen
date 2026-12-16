#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to generate all prime numbers up to a given limit using the Sieve of Eratosthenes
std::vector<bool> sieveOfEratosthenes(int limit) {
    std::vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= limit; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    int n;
    const int LIMIT = 65535; // Since the maximum input is 2^15 - 1 = 32767
    std::vector<bool> primes = sieveOfEratosthenes(LIMIT);

    while (std::cin >> n && n != 0) {
        int count = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (primes[i] && primes[n - i]) {
                ++count;
            }
        }
        std::cout << count << std::endl;
    }

    return 0;
}
