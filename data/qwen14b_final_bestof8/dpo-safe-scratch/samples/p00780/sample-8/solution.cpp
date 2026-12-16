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

// Function to generate all prime numbers up to a given limit using Sieve of Eratosthenes
std::vector<bool> sieve_of_eratosthenes(int limit) {
    std::vector<bool> primes(limit + 1, true);
    primes[0] = primes[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (primes[p]) {
            for (int multiple = p * p; multiple <= limit; multiple += p) {
                primes[multiple] = false;
            }
        }
    }
    return primes;
}

int main() {
    int n;
    std::vector<bool> primes(65536, false); // Generate primes up to 2^16

    // Precompute prime numbers
    primes = sieve_of_eratosthenes(65535);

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
