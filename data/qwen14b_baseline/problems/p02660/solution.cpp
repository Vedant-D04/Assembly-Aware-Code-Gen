#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to check if a number is prime
bool isPrime(long long n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Function to find the maximum number of operations
int maxOperations(long long N) {
    int count = 0;
    for (long long p = 2; p * p <= N; ++p) {
        if (isPrime(p)) {
            int e = 0;
            while (N % (p * p) == 0) {
                N /= p * p;
                e += 2;
            }
            if (N % p == 0) {
                N /= p;
                e += 1;
            }
            count += e;
        }
    }
    if (N > 1) {
        count += 1;
    }
    return count;
}

int main() {
    long long N;
    cin >> N;
    cout << maxOperations(N) << endl;
    return 0;
}
