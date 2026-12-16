#include <iostream>
#include <vector>
#include <cmath>

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

std::vector<int> generate_primes(int max_val) {
    std::vector<int> primes;
    for (int i = 2; i <= max_val; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int count_consecutive_prime_sums(const std::vector<int>& primes, int target) {
    int count = 0;
    int n = primes.size();
    for (int start = 0; start < n; ++start) {
        int sum = 0;
        for (int end = start; end < n && sum < target; ++end) {
            sum += primes[end];
            if (sum == target) {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    int max_input = 10000;
    std::vector<int> primes = generate_primes(max_input);
    
    int num;
    while (std::cin >> num) {
        if (num == 0) break;
        std::cout << count_consecutive_prime_sums(primes, num) << '\n';
    }
    
    return 0;
}
