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
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (long long i = 3; i * i <= n; i += 2) {
        // While i divides n, add i and divide n
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                count++;
            }
            factors.push_back({i, count});
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
    return factors;
}

// Function to calculate the maximum number of coprime divisors
int maxCoprimeDivisors(long long a, long long b) {
    // Get prime factorizations of a and b
    auto fa = primeFactorization(a);
    auto fb = primeFactorization(b);
    
    // Merge the factorizations
    vector<pair<long long, int>> mergedFactors;
    int i = 0, j = 0;
    while (i < fa.size() && j < fb.size()) {
        if (fa[i].first < fb[j].first) {
            mergedFactors.push_back(fa[i]);
            i++;
        } else if (fa[i].first > fb[j].first) {
            mergedFactors.push_back(fb[j]);
            j++;
        } else {
            mergedFactors.push_back({fa[i].first, min(fa[i].second, fb[j].second)});
            i++;
            j++;
        }
    }
    while (i < fa.size()) {
        mergedFactors.push_back(fa[i]);
        i++;
    }
    while (j < fb.size()) {
        mergedFactors.push_back(fb[j]);
        j++;
    }
    
    // Calculate the result
    int result = 1;
    for (const auto& factor : mergedFactors) {
        result *= (factor.second + 1);
    }
    return result;
}

int main() {
    long long a, b;
    cin >> a >> b;
    cout << maxCoprimeDivisors(a, b) << endl;
    return 0;
}
