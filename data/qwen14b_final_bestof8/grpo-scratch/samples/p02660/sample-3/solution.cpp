#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to perform prime factorization
vector<pair<long long, int>> primeFactorize(long long n) {
    vector<pair<long long, int>> factors;
    // Check for number of 2s that divide n
    if (n % 2 == 0) {
        int count = 0;
        while (n % 2 == 0) {
            n /= 2;
            count++;
        }
        factors.push_back({2, count});
    }
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                count++;
            }
            factors.push_back({i, count});
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
    return factors;
}

int main() {
    long long N;
    cin >> N;
    
    // Get the prime factorization of N
    auto factors = primeFactorize(N);
    
    // The maximum number of operations is the sum of the exponents in the factorization
    int maxOperations = 0;
    for (const auto& factor : factors) {
        maxOperations += factor.second;
    }
    
    cout << maxOperations << endl;
    
    return 0;
}
