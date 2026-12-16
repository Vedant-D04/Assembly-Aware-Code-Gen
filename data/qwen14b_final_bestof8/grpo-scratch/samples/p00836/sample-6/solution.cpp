#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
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

// Function to count the number of representations of a number as a sum of consecutive primes
int count_representations(int number, const std::vector<int>& primes) {
    int count = 0;
    int n = primes.size();
    
    // Try all possible starting points for the consecutive primes
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        // Add consecutive primes until the sum exceeds or equals the number
        for (int end = start; end < n && sum < number; ++end) {
            sum += primes[end];
            if (sum == number) {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    std::vector<int> primes = generate_primes(10000);
    
    int number;
    while (std::cin >> number) {
        if (number == 0) break;
        int result = count_representations(number, primes);
        std::cout << result << std::endl;
    }
    
    return 0;
}
