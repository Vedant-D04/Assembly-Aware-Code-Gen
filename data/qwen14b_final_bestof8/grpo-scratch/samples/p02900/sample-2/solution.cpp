#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to compute the prime factorization of a number
vector<pair<long long, int>> primeFactorization(long long n) {
    vector<pair<long long, int>> factors;
    // Check for number of 2s
    int count = 0;
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    if (count > 0) {
        factors.push_back({2, count});
    }
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(n); i += 2) {
        count = 0;
        while (n % i == 0) {
            n /= i;
            count++;
        }
        if (count > 0) {
            factors.push_back({i, count});
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
    return factors;
}

// Function to calculate the maximum number of coprime common divisors
int maxCoprimeDivisors(long long A, long long B) {
    auto factorsA = primeFactorization(A);
    auto factorsB = primeFactorization(B);
    
    // Merge the factors, keeping the maximum power for each prime
    vector<pair<long long, int>> mergedFactors;
    int i = 0, j = 0;
    while (i < factorsA.size() && j < factorsB.size()) {
        if (factorsA[i].first < factorsB[j].first) {
            mergedFactors.push_back(factorsA[i]);
            i++;
        } else if (factorsA[i].first > factorsB[j].first) {
            mergedFactors.push_back(factorsB[j]);
            j++;
        } else {
            mergedFactors.push_back({factorsA[i].first, max(factorsA[i].second, factorsB[j].second)});
            i++;
            j++;
        }
    }
    while (i < factorsA.size()) {
        mergedFactors.push_back(factorsA[i]);
        i++;
    }
    while (j < factorsB.size()) {
        mergedFactors.push_back(factorsB[j]);
        j++;
    }
    
    // The maximum number of coprime common divisors is the number of unique prime factors
    return mergedFactors.size();
}

int main() {
    long long A, B;
    cin >> A >> B;
    cout << maxCoprimeDivisors(A, B) << endl;
    return 0;
}
