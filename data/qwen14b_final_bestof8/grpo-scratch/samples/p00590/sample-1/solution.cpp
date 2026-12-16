#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num <= 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    while (std::cin >> N) {
        std::vector<int> primes;
        for (int i = 2; i <= N; ++i) {
            if (isPrime(i)) {
                primes.push_back(i);
            }
        }

        int count = 0;
        int left = 0;
        int right = primes.size() - 1;
        while (left < right) {
            count++;
            left++;
            right--;
        }

        std::cout << count << "\n";
    }

    return 0;
}
