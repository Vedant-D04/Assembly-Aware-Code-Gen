#include <iostream>
#include <vector>

using namespace std;

// Function to compute the GCD using the Euclidean algorithm
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to perform prime factorization and count distinct prime factors
int countDistinctPrimeFactors(long long n) {
    vector<bool> is_prime(n + 1, true);
    int count = 0;

    for (long long p = 2; p * p <= n; ++p) {
        if (is_prime[p] && n % p == 0) {
            ++count;
            while (n % p == 0) {
                n /= p;
            }
        }
    }

    if (n > 1) {
        ++count;
    }

    return count;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Compute the GCD of A and B
    long long g = gcd(A, B);

    // Count the distinct prime factors of the GCD
    int result = countDistinctPrimeFactors(g);

    // Output the result
    cout << result << endl;

    return 0;
}
