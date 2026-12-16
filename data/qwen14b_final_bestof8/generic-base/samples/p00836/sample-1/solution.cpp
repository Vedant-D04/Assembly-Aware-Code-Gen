#include <iostream>
#include <vector>
#include <cmath>

std::vector<int> generatePrimes(int max) {
    std::vector<bool> isPrime(max + 1, true);
    std::vector<int> primes;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= max; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= max; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return primes;
}

int countConsecutivePrimeSums(int n, const std::vector<int>& primes) {
    int count = 0;
    int sum = 0;
    int start = 0;
    for (int end = 0; end < primes.size(); ++end) {
        sum += primes[end];
        while (sum > n) {
            sum -= primes[start++];
        }
        if (sum == n) {
            ++count;
        }
    }
    return count;
}

int main() {
    int n;
    std::vector<int> primes = generatePrimes(10000);
    while (std::cin >> n && n != 0) {
        std::cout << countConsecutivePrimeSums(n, primes) << std::endl;
    }
    return 0;
}
