#include <iostream>
#include <vector>
#include <cmath>

bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

std::vector<int> generatePrimes(int max) {
    std::vector<int> primes;
    for (int i = 2; i <= max; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int countConsecutivePrimeSumRepresentations(int n, const std::vector<int>& primes) {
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
    std::vector<int> primes = generatePrimes(10000);
    int n;
    while (std::cin >> n && n != 0) {
        std::cout << countConsecutivePrimeSumRepresentations(n, primes) << std::endl;
    }
    return 0;
}
