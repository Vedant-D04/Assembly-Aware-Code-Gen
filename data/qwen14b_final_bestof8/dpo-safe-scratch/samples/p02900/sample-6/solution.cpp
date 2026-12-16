#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to compute the prime factorization of a number
vector<pair<long long, int>> primeFactorization(long long n) {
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
    // n must be odd at this point, thus skip even numbers
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                count++;
            }
            factors.push_back({i, count});
        }
    }
    // This condition is to check if n is a prime number
    // greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    // Get prime factorizations of A and B
    auto factorsA = primeFactorization(A);
    auto factorsB = primeFactorization(B);
    
    // Merge the factorizations, keeping track of the minimum power for each prime
    vector<pair<long long, int>> mergedFactors;
    size_t i = 0, j = 0;
    while (i < factorsA.size() && j < factorsB.size()) {
        if (factorsA[i].first < factorsB[j].first) {
            mergedFactors.push_back(factorsA[i]);
            i++;
        } else if (factorsA[i].first > factorsB[j].first) {
            mergedFactors.push_back(factorsB[j]);
            j++;
        } else {
            mergedFactors.push_back({factorsA[i].first, min(factorsA[i].second, factorsB[j].second)});
            i++;
            j++;
        }
    }
    // Add remaining factors from A or B
    while (i < factorsA.size()) {
        mergedFactors.push_back(factorsA[i]);
        i++;
    }
    while (j < factorsB.size()) {
        mergedFactors.push_back(factorsB[j]);
        j++;
    }
    
    // The answer is the sum of the powers of the primes in the merged factorization
    int ans = 0;
    for (const auto& factor : mergedFactors) {
        ans += factor.second;
    }
    
    cout << ans << endl;
    return 0;
}
