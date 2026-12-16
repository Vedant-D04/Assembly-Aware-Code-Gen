#include <iostream>
#include <vector>
#include <cmath>

// Function to generate all prime numbers up to n using the Sieve of Eratosthenes
std::vector<int> generatePrimes(int n) {
    std::vector<bool> isPrime(n + 1, true);
    std::vector<int> primes;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return primes;
}

// Function to count the number of representations of a number as a sum of consecutive primes
int countConsecutivePrimeSumRepresentations(int num, const std::vector<int>& primes) {
    int count = 0;
    int n = primes.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n; ++end) {
            sum += primes[end];
            if (sum == num) {
                ++count;
            } else if (sum > num) {
                break;
            }
        }
    }
    return count;
}

int main() {
    std::vector<int> primes = generatePrimes(10000);
    int num;
    while (std::cin >> num && num != 0) {
        std::cout << countConsecutivePrimeSumRepresentations(num, primes) << std::endl;
    }
    return 0;
}
