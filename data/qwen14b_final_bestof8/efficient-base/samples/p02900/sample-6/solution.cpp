#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

// Function to perform prime factorization
vector<pair<ll, int>> prime_factors(ll n) {
    vector<pair<ll, int>> factors;
    // Check for number of 2s
    if (n % 2 == 0) {
        int count = 0;
        while (n % 2 == 0) {
            n /= 2;
            count++;
        }
        factors.emplace_back(2, count);
    }
    // Check for odd factors from 3 onwards
    for (ll i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            int count = 0;
            while (n % i == 0) {
                n /= i;
                count++;
            }
            factors.emplace_back(i, count);
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors.emplace_back(n, 1);
    }
    return factors;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B;
    cin >> A >> B;

    // Get prime factorizations of A and B
    auto factorsA = prime_factors(A);
    auto factorsB = prime_factors(B);

    // Merge the factors and count unique primes
    vector<ll> unique_primes;
    for (const auto& factor : factorsA) {
        unique_primes.push_back(factor.first);
    }
    for (const auto& factor : factorsB) {
        unique_primes.push_back(factor.first);
    }
    sort(unique_primes.begin(), unique_primes.end());
    unique_primes.erase(unique(unique_primes.begin(), unique_primes.end()), unique_primes.end());

    // The maximum number of coprime divisors is the number of unique primes
    cout << unique_primes.size() << '\n';

    return 0;
}
