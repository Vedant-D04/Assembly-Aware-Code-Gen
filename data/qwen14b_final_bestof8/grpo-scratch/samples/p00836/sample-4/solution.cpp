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

// Generate all prime numbers up to a given limit using the Sieve of Eratosthenes
std::vector<int> generatePrimes(int limit) {
    std::vector<bool> sieve(limit + 1, true);
    sieve[0] = sieve[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (sieve[p]) {
            for (int i = p * p; i <= limit; i += p) {
                sieve[i] = false;
            }
        }
    }
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (sieve[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

// Function to count the number of representations of a number as a sum of consecutive primes
int countConsecutivePrimeSumRepresentations(int n) {
    std::vector<int> primes = generatePrimes(n);
    int count = 0;
    int size = primes.size();
    
    for (int start = 0; start < size; ++start) {
        int sum = 0;
        for (int end = start; end < size; ++end) {
            sum += primes[end];
            if (sum == n) {
                ++count;
            } else if (sum > n) {
                break;
            }
        }
    }
    return count;
}

int main() {
    int n;
    while (std::cin >> n && n != 0) {
        std::cout << countConsecutivePrimeSumRepresentations(n) << std::endl;
    }
    return 0;
}
