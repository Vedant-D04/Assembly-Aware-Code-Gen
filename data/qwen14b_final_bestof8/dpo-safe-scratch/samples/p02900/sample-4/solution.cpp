#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to compute the GCD of two numbers
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to get distinct prime factors of a number
vector<long long> distinct_prime_factors(long long n) {
    vector<long long> primes;
    // Check for number of 2s that divide n
    if (n % 2 == 0) {
        primes.push_back(2);
        while (n % 2 == 0) {
            n /= 2;
        }
    }
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (long long i = 3; i <= sqrt(n); i += 2) {
        // While i divides n, add i and divide n
        if (n % i == 0) {
            primes.push_back(i);
            while (n % i == 0) {
                n /= i;
            }
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        primes.push_back(n);
    }
    return primes;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Compute the GCD of A and B
    long long g = gcd(A, B);

    // Get the distinct prime factors of the GCD
    vector<long long> primes = distinct_prime_factors(g);

    // Output the number of distinct prime factors
    cout << primes.size() << endl;

    return 0;
}
