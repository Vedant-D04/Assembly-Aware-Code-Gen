#include <iostream>
#include <map>
#include <cmath>

using namespace std;

// Function to calculate prime factorization
map<long long, int> prime_factors(long long n) {
    map<long long, int> factors;
    for (long long i = 2; i * i <= n; ++i) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    if (n > 1) {
        factors[n]++;
    }
    return factors;
}

// Function to calculate the maximum number of coprime divisors
int max_coprime_divisors(long long A, long long B) {
    map<long long, int> factors_A = prime_factors(A);
    map<long long, int> factors_B = prime_factors(B);
    
    // Combine factors with minimum exponents
    map<long long, int> common_factors;
    for (const auto& [prime, exp] : factors_A) {
        if (factors_B.find(prime) != factors_B.end()) {
            common_factors[prime] = min(exp, factors_B[prime]);
        }
    }
    
    // Calculate the product of (exponent + 1)
    int result = 1;
    for (const auto& [_, exp] : common_factors) {
        result *= (exp + 1);
    }
    
    return result;
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    cout << max_coprime_divisors(A, B) << endl;
    
    return 0;
}
