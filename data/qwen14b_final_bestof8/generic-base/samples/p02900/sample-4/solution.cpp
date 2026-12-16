#include <iostream>
#include <cmath>

using namespace std;

int main() {
    long long A, B;
    cin >> A >> B;

    // Compute GCD using Euclidean algorithm
    auto gcd = [](long long x, long long y) {
        while (y != 0) {
            long long temp = y;
            y = x % y;
            x = temp;
        }
        return x;
    };

    long long g = gcd(A, B);

    // Count distinct prime factors of GCD
    int prime_factors_count = 0;
    long long n = g;

    // Check for number of 2s that divide n
    if (n % 2 == 0) {
        prime_factors_count++;
        while (n % 2 == 0) {
            n /= 2;
        }
    }

    // n must be odd at this point, thus skip even numbers
    for (long long i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) {
            prime_factors_count++;
            while (n % i == 0) {
                n /= i;
            }
        }
    }

    // This condition is to check if n is a prime number greater than 2
    if (n > 2) {
        prime_factors_count++;
    }

    cout << prime_factors_count << endl;

    return 0;
}
