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

// Function to generate all prime numbers up to a given limit
std::vector<int> generate_primes(int limit) {
    std::vector<int> primes;
    for (int num = 2; num <= limit; ++num) {
        if (is_prime(num)) {
            primes.push_back(num);
        }
    }
    return primes;
}

// Main function to solve the problem
int main() {
    int even_number;
    while ((even_number = std::cin >> even_number) != 0) {
        if (even_number % 2 != 0) continue; // Skip odd numbers

        std::vector<int> primes = generate_primes(even_number / 2);
        int count = 0;

        for (size_t i = 0; i < primes.size(); ++i) {
            for (size_t j = i + 1; j < primes.size(); ++j) {
                if (primes[i] + primes[j] == even_number) {
                    count++;
                }
            }
        }

        std::cout << count << std::endl;
    }

    return 0;
}
