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

// Function to generate all prime numbers up to a given limit
std::vector<int> generatePrimes(int limit) {
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int main() {
    int n;
    std::vector<int> primes = generatePrimes(65535); // Generate primes up to 2^16 - 1

    while (std::cin >> n) {
        if (n == 0) break;

        int count = 0;
        for (size_t i = 0; i < primes.size(); ++i) {
            int p1 = primes[i];
            int p2 = n - p1;
            if (p2 < p1) break; // Ensure p1 <= p2 to avoid counting duplicates
            if (isPrime(p2)) {
                ++count;
            }
        }

        std::cout << count << std::endl;
    }

    return 0;
}
