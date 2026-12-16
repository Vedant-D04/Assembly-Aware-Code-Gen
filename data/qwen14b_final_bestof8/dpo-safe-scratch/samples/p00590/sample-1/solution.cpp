#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

// Function to count pairs of primes
int count_prime_pairs(int N) {
    std::vector<int> primes;
    for (int i = 1; i <= N; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    int count = 0;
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
        std::cout << count_prime_pairs(N) << std::endl;
    }
    return 0;
}
