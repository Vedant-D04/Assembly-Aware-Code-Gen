#include <iostream>
#include <vector>

bool is_prime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    std::vector<int> primes;
    for (int i = 2; i <= 10000; ++i) {
        if (is_prime(i)) {
            primes.push_back(i);
        }
    }

    int n;
    while (std::cin >> n && n != 0) {
        int count = 0;
        for (size_t start = 0; start < primes.size(); ++start) {
            int sum = 0;
            for (size_t end = start; end < primes.size(); ++end) {
                sum += primes[end];
                if (sum == n) {
                    ++count;
                } else if (sum > n) {
                    break;
                }
            }
        }
        std::cout << count << std::endl;
    }
    return 0;
}
