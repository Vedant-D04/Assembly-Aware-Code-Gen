#include <iostream>
#include <unordered_map>
#include <vector>
#include <cmath>

using namespace std;

// Function to perform prime factorization
unordered_map<long long, int> primeFactorization(long long n) {
    unordered_map<long long, int> factors;
    // Check for number of 2s that divide n
    while (n % 2 == 0) {
        factors[2]++;
        n /= 2;
    }
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (long long i = 3; i <= sqrt(n); i += 2) {
        // While i divides n, add i and divide n
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        factors[n]++;
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Get prime factorizations of A and B
    auto factorsA = primeFactorization(A);
    auto factorsB = primeFactorization(B);

    // Calculate the greatest common divisor (GCD) using the prime factors
    unordered_map<long long, int> gcdFactors;
    for (const auto& [prime, exp] : factorsA) {
        if (factorsB.find(prime) != factorsB.end()) {
            gcdFactors[prime] = min(exp, factorsB[prime]);
        }
    }

    // The number of ways to choose coprime divisors is the product of (exponent + 1) for each prime factor
    int maxDivisors = 1;
    for (const auto& [_, exp] : gcdFactors) {
        maxDivisors *= (exp + 1);
    }

    cout << maxDivisors << endl;
    return 0;
}
