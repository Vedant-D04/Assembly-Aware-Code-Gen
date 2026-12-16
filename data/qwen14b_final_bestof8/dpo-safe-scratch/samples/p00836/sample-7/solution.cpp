#include <iostream>
#include <vector>
#include <algorithm>

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

std::vector<int> generatePrimes(int maxNum) {
    std::vector<int> primes;
    for (int i = 2; i <= maxNum; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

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
        int result = countConsecutivePrimeSumRepresentations(num, primes);
        std::cout << result << std::endl;
    }
    return 0;
}
