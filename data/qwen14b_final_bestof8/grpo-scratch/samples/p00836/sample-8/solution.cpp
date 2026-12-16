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

int countConsecutivePrimeSums(int num, const std::vector<int>& primes) {
    int count = 0;
    int n = primes.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n && sum <= num; ++end) {
            sum += primes[end];
            if (sum == num) {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    int num;
    std::vector<int> primes = generatePrimes(10000);
    
    while (std::cin >> num) {
        if (num == 0) break;
        std::cout << countConsecutivePrimeSums(num, primes) << std::endl;
    }
    
    return 0;
}
