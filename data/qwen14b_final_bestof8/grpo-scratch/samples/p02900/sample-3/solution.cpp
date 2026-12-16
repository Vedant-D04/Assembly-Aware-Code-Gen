#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to perform prime factorization and return a vector of prime factors with their powers
vector<pair<long long, int>> primeFactorize(long long n) {
    vector<pair<long long, int>> factors;
    // Check for number of 2s that divide n
    int count = 0;
    while (n % 2 == 0) {
        n /= 2;
        count++;
    }
    if (count > 0) {
        factors.push_back({2, count});
    }
    // n must be odd at this point, so a skip of 2 (i.e., i = i + 2) can be used
    for (long long i = 3; i <= sqrt(n); i += 2) {
        // While i divides n, add i and divide n
        count = 0;
        while (n % i == 0) {
            n /= i;
            count++;
        }
        if (count > 0) {
            factors.push_back({i, count});
        }
    }
    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        factors.push_back({n, 1});
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Get prime factorizations of A and B
    auto factorsA = primeFactorize(A);
    auto factorsB = primeFactorize(B);

    // Create a map to store the maximum power of each prime factor
    vector<pair<long long, int>> commonFactors;
    for (const auto& factorA : factorsA) {
        for (const auto& factorB : factorsB) {
            if (factorA.first == factorB.first) {
                commonFactors.push_back({factorA.first, max(factorA.second, factorB.second)});
                break;
            }
        }
    }

    // The maximum number of divisors that can be chosen is the product of (power + 1)
    int result = 1;
    for (const auto& factor : commonFactors) {
        result *= (factor.second + 1);
    }

    cout << result << endl;
    return 0;
}
