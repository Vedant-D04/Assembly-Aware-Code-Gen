#include <iostream>
#include <vector>

using namespace std;

// Function to count the number of primes less than or equal to n
int countPrimes(int n) {
    if (n < 2) return 0;

    // Sieve of Eratosthenes
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }

    int count = 0;
    for (bool prime : is_prime) {
        if (prime) ++count;
    }
    return count;
}

int main() {
    int n;
    while (cin >> n) {
        cout << countPrimes(n) << endl;
    }
    return 0;
}
