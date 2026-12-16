#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Function to generate prime numbers up to a given limit using Sieve of Eratosthenes
void sieve_of_eratosthenes(int n, vector<bool>& is_prime) {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAXN = 10000;
    vector<bool> is_prime(MAXN + 1, true);
    sieve_of_eratosthenes(MAXN, is_prime);

    vector<int> primes;
    for (int i = 2; i <= MAXN; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
        }
    }

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        int left = 0, right = 0;
        int current_sum = 0;

        while (right < primes.size()) {
            if (current_sum < n) {
                current_sum += primes[right++];
            } else if (current_sum > n) {
                current_sum -= primes[left++];
            } else {
                ++count;
                current_sum -= primes[left++];
            }
        }

        cout << count << '\n';
    }

    return 0;
}
