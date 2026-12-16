#include <bits/stdc++.h>
using namespace std;

// Function to count distinct prime factors of a number
int distinct_prime_factors(long long n) {
    int count = 0;
    // Check for number of 2s
    if (n % 2 == 0) {
        count++;
        while (n % 2 == 0) {
            n /= 2;
        }
    }
    // Check for odd factors from 3 onwards
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            count++;
            while (n % i == 0) {
                n /= i;
            }
        }
    }
    // If n is still greater than 2, then it is a prime number
    if (n > 2) {
        count++;
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long A, B;
    cin >> A >> B;

    // Calculate gcd of A and B
    long long g = __gcd(A, B);

    // Count distinct prime factors of gcd
    int result = distinct_prime_factors(g);

    // Output the result
    cout << result + 1 << '\n';

    return 0;
}
