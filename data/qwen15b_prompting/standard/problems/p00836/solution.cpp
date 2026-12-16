#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    int sqrt_n = std::sqrt(n);
    for (int i = 3; i <= sqrt_n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Function to find the sum of consecutive primes starting from a given number
int sum_of_consecutive_primes(int start) {
    int count = 0;
    int current_sum = 0;
    while (true) {
        if (!is_prime(start)) break;
        current_sum += start;
        count++;
        start++;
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
