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

    // Calculate the greatest common divisor (GCD) using the prime factorizations
    long long gcd = 1;
    for (const auto& factorA : factorsA) {
        for (const auto& factorB : factorsB) {
            if (factorA.first == factorB.first) {
                gcd *= pow(factorA.first, min(factorA.second, factorB.second));
                break;
            }
        }
    }

    // The number of distinct prime factors of the GCD is the answer
    int result = 0;
    for (const auto& factor : primeFactorization(gcd)) {
        result++;
    }

    cout << result << endl;

    return 0;
}
