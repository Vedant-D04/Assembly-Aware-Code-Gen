#include <iostream>
#include <vector>
#include <cmath>

bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= std::sqrt(num); i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int countPrimePairs(int N) {
    int count = 0;
    std::vector<int> primes;
    for (int i = 2; i <= N; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    int n = primes.size();
    for (int i = 0; i < n / 2; ++i) {
        if (primes[i] + primes[n - i - 1] <= N) {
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
