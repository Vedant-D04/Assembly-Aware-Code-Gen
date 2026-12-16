#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;

    int sqrtNum = std::sqrt(num);
    for (int i = 3; i <= sqrtNum; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to generate all prime numbers up to a given limit
std::vector<int> generatePrimes(int limit) {
    std::vector<int> primes;
    for (int num = 2; num <= limit; ++num) {
        if (isPrime(num)) {
            primes.push_back(num);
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
        std::vector<int> primes = generatePrimes(std::sqrt(num));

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
