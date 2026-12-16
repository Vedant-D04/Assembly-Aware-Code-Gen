#include <iostream>
#include <vector>
#include <cmath>

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int countPrimePairs(int N) {
    std::vector<int> primes;
    for (int i = 2; i <= N; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    
    int count = 0;
    int n = primes.size();
    for (int i = 0; i < n / 2; ++i) {
        if (primes[i] + primes[n - i - 1] == N + 1) {
            ++count;
        }
    }
    return count;
}

int main() {
    int N;
    while (std::cin >> N) {
        std::cout << countPrimePairs(N) << std::endl;
    }
    return 0;
}
