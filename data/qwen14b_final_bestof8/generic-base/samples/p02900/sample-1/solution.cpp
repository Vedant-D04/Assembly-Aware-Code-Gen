#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
    long long A, B;
    cin >> A >> B;

    // Calculate GCD using Euclidean algorithm
    auto gcd = [](long long a, long long b) {
        while (b != 0) {
            long long temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    };

    long long g = gcd(A, B);

    // Find prime factors of GCD
    unordered_set<long long> prime_factors;
    for (long long i = 2; i * i <= g; ++i) {
        while (g % i == 0) {
            prime_factors.insert(i);
            g /= i;
        }
    }
    if (g > 1) {
        prime_factors.insert(g);
    }

    // The number of coprime divisors is the size of the set of prime factors
    cout << prime_factors.size() << endl;

    return 0;
}
