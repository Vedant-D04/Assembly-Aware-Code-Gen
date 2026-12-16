#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;

    int sqrt_num = std::sqrt(num);
    for (int i = 3; i <= sqrt_num; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to count pairs of primes
int count_pairs_of_primes(int n) {
    int count = 0;
    // Counting pairs from 1 to n
    for (int i = 2; i <= n; ++i) {
        if (is_prime(i)) {
            // Counting pairs with i as one of the primes
            count += n - i + 1;
        }
    }
    // Subtracting pairs counted twice (once for each prime)
    return count / 2;
}

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        std::cout << count_pairs_of_primes(n) << std::endl;
    }
    return 0;
}
