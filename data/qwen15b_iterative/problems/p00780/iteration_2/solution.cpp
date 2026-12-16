#include <iostream>
#include <vector>

// Function to generate all prime numbers up to a given limit using the Sieve of Eratosthenes
std::vector<int> sieveOfEratosthenes(int limit) {
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i * i <= limit; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                isPrime[j] = false;
            }
        }
    }

    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }

    return primes;
}

// Main function to solve the problem
int main() {
    while (true) {
        int num;
        std::cin >> num;
        if (num == 0) break;

        // Generate all prime numbers up to the square root of the current number
        std::vector<int> primes = sieveOfEratosthenes(std::sqrt(num));

        int count = 0;
        for (int i = 0; i < primes.size(); ++i) {
            for (int j = i + 1; j < primes.size(); ++j) {
                if (primes[i] + primes[j] == num) {
                    count++;
                }
            }
        }

        std::cout << count << std::endl;
    }

    return 0;
}
