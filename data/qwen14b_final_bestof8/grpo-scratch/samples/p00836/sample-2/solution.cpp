#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all prime numbers up to a given limit using the Sieve of Eratosthenes
std::vector<bool> sieveOfEratosthenes(int maxNum) {
    std::vector<bool> isPrime(maxNum + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= std::sqrt(maxNum); ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= maxNum; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return isPrime;
}

int countConsecutivePrimeSumRepresentations(int n) {
    if (n < 2) return 0;

    // Generate all prime numbers up to n
    std::vector<bool> isPrime = sieveOfEratosthenes(n);
    std::vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }

    int count = 0;
    int left = 0, right = 0;
    int currentSum = 0;

    while (right < primes.size()) {
        if (currentSum < n) {
            currentSum += primes[right++];
        } else if (currentSum > n) {
            currentSum -= primes[left++];
        } else {
            ++count;
            currentSum -= primes[left++];
        }
    }

    return count;
}

int main() {
    int n;
    while (std::cin >> n) {
        if (n == 0) break;
        std::cout << countConsecutivePrimeSumRepresentations(n) << std::endl;
    }
    return 0;
}
