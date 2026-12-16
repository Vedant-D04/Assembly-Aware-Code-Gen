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

std::vector<int> generate_primes(int max_n) {
    std::vector<int> primes;
    for (int i = 2; i <= max_n; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int count_representations(int n, const std::vector<int>& primes) {
    int count = 0;
    int size = primes.size();
    for (int start = 0; start < size; ++start) {
        int sum = 0;
        for (int end = start; end < size && sum < n; ++end) {
            sum += primes[end];
            if (sum == n) {
                ++count;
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
