#include <iostream>
#include <map>
#include <vector>
#include <cmath>

using namespace std;

// Function to calculate prime factors and their powers
map<long long, int> prime_factors(long long n) {
    map<long long, int> factors;
    // Check for number of 2s
    while (n % 2 == 0) {
        factors[2]++;
        n /= 2;
    }
    // Check for odd factors from 3 onwards
    for (long long i = 3; i <= sqrt(n); i += 2) {
        while (n % i == 0) {
            factors[i]++;
            n /= i;
        }
    }
    // If n is a prime number greater than 2
    if (n > 2) {
        factors[n]++;
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;

    // Get prime factorizations of A and B
    auto factors_A = prime_factors(A);
    auto factors_B = prime_factors(B);

    // Find the common prime factors
    vector<int> powers;
    for (const auto& [prime, power] : factors_A) {
        if (factors_B.find(prime) != factors_B.end()) {
            powers.push_back(min(power, factors_B[prime]));
        }
    }

    // Calculate the maximum number of coprime divisors
    int result = 1;
    for (int power : powers) {
        result *= (power + 1);
    }

    cout << result << endl;

    return 0;
}
