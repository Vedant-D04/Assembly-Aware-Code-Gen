#include <iostream>
#include <vector>

using namespace std;

// Function to generate a list of prime numbers up to a given limit using the Sieve of Eratosthenes
vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    int n;
    // Generate prime numbers up to 2^15 - 1 (32767)
    vector<bool> primes = sieve(32767);

    while (cin >> n && n != 0) {
        int count = 0;
        // Check pairs of primes that sum up to n
        for (int i = 2; i <= n / 2; ++i) {
            if (primes[i] && primes[n - i]) {
                ++count;
            }
        }
        cout << count << endl;
    }

    return 0;
}
