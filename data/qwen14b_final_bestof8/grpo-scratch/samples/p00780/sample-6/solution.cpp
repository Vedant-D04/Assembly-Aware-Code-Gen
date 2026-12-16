#include <iostream>
#include <vector>
#include <cmath>

// Function to generate a list of prime numbers up to a given limit using the Sieve of Eratosthenes
std::vector<bool> sieveOfEratosthenes(int limit) {
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= std::sqrt(limit); ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}

// Function to count the number of unique prime pairs for a given even number
int countGoldbachPairs(int n, const std::vector<bool>& isPrime) {
    int count = 0;
    for (int i = 2; i <= n / 2; ++i) {
        if (isPrime[i] && isPrime[n - i]) {
            ++count;
        }
    }
    return count;
}

int main() {
    int limit = 32768; // Since the maximum input is 2^15, we need primes up to 32768
    std::vector<bool> isPrime = sieveOfEratosthenes(limit);

    int n;
    while (std::cin >> n && n != 0) {
        std::cout << countGoldbachPairs(n, isPrime) << std::endl;
    }

    return 0;
}
