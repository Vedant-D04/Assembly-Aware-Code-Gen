#include <iostream>
#include <vector>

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

// Function to find the largest power of a prime that divides N
int max_power_of_prime(int n, int p) {
    int power = 0;
    while (n % p == 0) {
        power++;
        n /= p;
    }
    return power;
}

// Main function to solve the problem
int main() {
    int N;
    std::cin >> N;

    // Find the largest power of each prime factor that divides N
    std::vector<int> prime_factors;
    for (int i = 2; i * i <= N; ++i) {
        while (is_prime(i) && N % i == 0) {
            prime_factors.push_back(i);
            N /= i;
        }
    }
    if (N > 1) {
        prime_factors.push_back(N);
    }

    // Calculate the maximum number of times the operation can be applied
    int max_operations = 0;
    for (int factor : prime_factors) {
        max_operations += max_power_of_prime(N, factor);
    }

    std::cout << max_operations << std::endl;

    return 0;
}
