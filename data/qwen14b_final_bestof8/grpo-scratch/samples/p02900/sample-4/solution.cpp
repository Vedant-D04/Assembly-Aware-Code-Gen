#include <iostream>
#include <map>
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

// Function to get the prime factors of a number
map<long long, int> prime_factors(long long n) {
    map<long long, int> factors;
    // Check for number of 2s
    while (n % 2 == 0) {
        factors[2]++;
        n /= 2;
    }
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(n); i += 2) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors[n]++;
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    // Compute the GCD of A and B
    long long g = gcd(A, B);
    
    // Get the prime factors of the GCD
    map<long long, int> factors = prime_factors(g);
    
    // The number of distinct prime factors is the answer
    cout << factors.size() << endl;
    
    return 0;
}
