#include <iostream>
#include <vector>
using namespace std;

// Function to check if a number is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// Precompute prime numbers up to 10000
vector<bool> primes(10001);
void precomputePrimes() {
    for (int i = 2; i <= 10000; ++i) {
        primes[i] = isPrime(i);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precomputePrimes();

    int N;
    while (cin >> N) {
        int count = 0;
        for (int i = 1; i <= (N + 1) / 2; ++i) {
            if (primes[i] && primes[N - i + 1]) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
