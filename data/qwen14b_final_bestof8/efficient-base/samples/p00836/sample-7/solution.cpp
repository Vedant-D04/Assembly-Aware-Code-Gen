#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to generate prime numbers up to n using the Sieve of Eratosthenes
vector<int> generatePrimes(int n) {
    vector<bool> isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
        }
    }
    return primes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    vector<int> primes = generatePrimes(10000);

    while (cin >> n && n != 0) {
        int count = 0;
        int sum = 0;
        int left = 0;

        for (int right = 0; right < primes.size(); ++right) {
            sum += primes[right];

            while (sum > n) {
                sum -= primes[left++];
            }

            if (sum == n) {
                ++count;
            }
        }

        cout << count << '\n';
    }

    return 0;
}
