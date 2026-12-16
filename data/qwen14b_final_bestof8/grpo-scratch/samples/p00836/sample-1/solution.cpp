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

// Generate a list of prime numbers up to a given limit
std::vector<int> generate_primes(int limit) {
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

// Function to count the number of representations of n as a sum of consecutive primes
int count_representations(int n, const std::vector<int>& primes) {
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
    int n;
    std::vector<int> primes = generate_primes(10000);
    
    while (std::cin >> n && n != 0) {
        std::cout << count_representations(n, primes) << std::endl;
    }
    
    return 0;
}
