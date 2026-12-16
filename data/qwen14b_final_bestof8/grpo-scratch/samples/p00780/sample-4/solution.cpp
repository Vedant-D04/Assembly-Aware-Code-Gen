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

std::vector<int> generate_primes(int max_num) {
    std::vector<int> primes;
    for (int i = 2; i <= max_num; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }
    return primes;
}

int count_goldbach_pairs(int n, const std::vector<int>& primes) {
    int count = 0;
    int left = 0;
    int right = primes.size() - 1;
    
    while (left <= right) {
        int sum = primes[left] + primes[right];
        if (sum == n) {
            ++count;
            ++left;
            --right;
        } else if (sum < n) {
            ++left;
        } else {
            --right;
        }
    }
    
    return count;
}

int main() {
    int n;
    const int max_num = 65535; // 2^16 - 1
    std::vector<int> primes = generate_primes(max_num);
    
    while (std::cin >> n) {
        if (n == 0) break;
        int result = count_goldbach_pairs(n, primes);
        std::cout << result << std::endl;
    }
    
    return 0;
}
