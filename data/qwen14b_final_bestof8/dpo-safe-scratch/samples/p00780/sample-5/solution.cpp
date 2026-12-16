#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to generate all prime numbers up to a given limit using the Sieve of Eratosthenes
vector<bool> sieve_of_eratosthenes(int limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= sqrt(limit); ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= limit; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    int n;
    const int MAX_LIMIT = 32768; // Since 2^15 = 32768
    vector<bool> is_prime = sieve_of_eratosthenes(MAX_LIMIT);

    while (cin >> n) {
        if (n == 0) break;
        
        int count = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (is_prime[i] && is_prime[n - i]) {
                ++count;
            }
        }
        
        cout << count << endl;
    }

    return 0;
}
