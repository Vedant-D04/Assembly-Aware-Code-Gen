#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to calculate the prime factorization of a number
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
    for (long long i = 3; i <= sqrt(n); i += 2) {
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

int main() {
    long long A, B;
    cin >> A >> B;

    // Get the prime factorizations of A and B
    auto factorsA = primeFactorization(A);
    auto factorsB = primeFactorization(B);

    // Create a map to store the minimum power of each prime factor in the common divisors
    vector<pair<long long, int>> commonFactors;
    for (const auto& factorA : factorsA) {
        for (const auto& factorB : factorsB) {
            if (factorA.first == factorB.first) {
                commonFactors.push_back({factorA.first, min(factorA.second, factorB.second)});
                break;
            }
        }
    }

    // Calculate the maximum number of coprime divisors
    int maxDivisors = 1;
    for (const auto& factor : commonFactors) {
        maxDivisors *= (factor.second + 1);
    }

    cout << maxDivisors - 1 << endl; // Subtract 1 to exclude the divisor 1

    return 0;
}
