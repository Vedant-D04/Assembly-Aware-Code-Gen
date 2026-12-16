#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Function to find the sum of consecutive primes starting from a given number
int sum_of_consecutive_primes(int start) {
    int count = 0;
    int current_sum = 0;
    std::vector<int> primes;

    // Generate prime numbers up to the square root of the start
    for (int i = 2; i <= sqrt(start); ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }

    // Find the sum of consecutive primes
    for (const auto& p : primes) {
        current_sum += p;
        while (current_sum > start && !primes.empty()) {
            current_sum -= primes.front();
            primes.erase(primes.begin());
        }
        if (current_sum == start) {
            count++;
        }
    }

    return count;
}

int main() {
    int num;
    while ((std::cin >> num) && num != 0) {
        std::cout << sum_of_consecutive_primes(num) << std::endl;
    }
    return 0;
}
