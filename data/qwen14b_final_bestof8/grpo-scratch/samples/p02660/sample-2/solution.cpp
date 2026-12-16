#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool is_prime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to find the maximum number of operations
int max_operations(long long N) {
    int count = 0;
    // Check for each prime number p
    for (long long p = 2; p * p <= N; ++p) {
        if (is_prime(p)) {
            int e = 0;
            while (N % p == 0) {
                N /= p;
                e++;
            }
            if (e > 0) {
                count++;
            }
        }
    }
    // If N is still greater than 1, then it is a prime number itself
    if (N > 1) {
        count++;
    }
    return count;
}

int main() {
    long long N;
    cin >> N;
    cout << max_operations(N) << endl;
    return 0;
}
