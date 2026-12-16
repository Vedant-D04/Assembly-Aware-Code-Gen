#include <iostream>
#include <map>
#include <vector>
#include <cmath>

using namespace std;

// Function to perform prime factorization
map<long long, int> primeFactorization(long long n) {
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
    
    // Get prime factorizations of A and B
    map<long long, int> factorsA = primeFactorization(A);
    map<long long, int> factorsB = primeFactorization(B);
    
    // Find the common prime factors
    map<long long, int> commonFactors;
    for (const auto& factor : factorsA) {
        if (factorsB.find(factor.first) != factorsB.end()) {
            commonFactors[factor.first] = min(factor.second, factorsB[factor.first]);
        }
    }
    
    // Calculate the maximum number of coprime divisors
    int maxDivisors = 1;
    for (const auto& factor : commonFactors) {
        maxDivisors *= (factor.second + 1);
    }
    
    cout << maxDivisors - 1 << endl; // Subtract 1 to exclude the divisor '1'
    
    return 0;
}
