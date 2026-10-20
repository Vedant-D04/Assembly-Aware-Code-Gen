#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to generate all prime numbers up to a given limit using the Sieve of Eratosthenes
vector<int> generatePrimes(int limit) {
    vector<bool> isPrime(limit + 1, true);
    vector<int> primes;
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i <= limit; ++i) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j <= limit; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return primes;
}

// Function to count the number of ways to express n as a sum of k different primes
int countWays(vector<int>& primes, int n, int k) {
    int size = primes.size();
    vector<vector<int>> dp(n + 1, vector<int>(k + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < size; ++i) {
        for (int j = n; j >= primes[i]; --j) {
            for (int l = 1; l <= k; ++l) {
                dp[j][l] += dp[j - primes[i]][l - 1];
            }
        }
    }

    return dp[n][k];
}

int main() {
    int n, k;
    vector<int> primes = generatePrimes(1120);

    while (cin >> n >> k) {
        if (n == 0 && k == 0) break;
        cout << countWays(primes, n, k) << endl;
    }

    return 0;
}
