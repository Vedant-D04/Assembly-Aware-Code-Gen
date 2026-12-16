#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i * i <= num; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

// Function to find the largest power of a prime that divides a number
int maxPowerOfPrime(int num, int prime) {
    int count = 0;
    while (num % prime == 0) {
        count++;
        num /= prime;
    }
    return count;
}

// Function to solve the problem
int solve(int n) {
    vector<int> primes;
    // Find all prime factors of n
    for (int i = 2; i * i <= n; i++) {
        while (n % i == 0 && isPrime(i)) {
            primes.push_back(i);
            n /= i;
        }
    }
    if (n > 1) primes.push_back(n);

    int maxCount = 0;
    // Calculate the maximum number of times the operation can be applied
    for (int prime : primes) {
        int power = maxPowerOfPrime(n, prime);
        maxCount = max(maxCount, power);
    }

    return maxCount;
}

int main() {
    int n;
    cin >> n;
    cout << solve(n) << endl;
    return 0;
}
