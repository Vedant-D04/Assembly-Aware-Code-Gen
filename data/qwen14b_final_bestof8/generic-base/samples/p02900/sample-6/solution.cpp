#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to compute the prime factorization of a number
vector<pair<long long, int>> prime_factors(long long n) {
    vector<pair<long long, int>> factors;
    for (long long i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                ++count;
            }
            factors.emplace_back(i, count);
        }
    }
    if (n > 1) {
        factors.emplace_back(n, 1);
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Compute the prime factorizations of A and B
    auto factorsA = prime_factors(A);
    auto factorsB = prime_factors(B);

    // Find the common prime factors
    int result = 0;
    size_t i = 0, j = 0;
    while (i < factorsA.size() && j < factorsB.size()) {
        if (factorsA[i].first == factorsB[j].first) {
            ++result;
            ++i;
            ++j;
        } else if (factorsA[i].first < factorsB[j].first) {
            ++i;
        } else {
            ++j;
        }
    }

    cout << result << endl;
    return 0;
}
