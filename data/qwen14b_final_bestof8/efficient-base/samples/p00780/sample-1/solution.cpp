#include <iostream>
#include <vector>

using namespace std;

// Function to perform Sieve of Eratosthenes and return a vector of primes up to max_num
vector<bool> sieve(int max_num) {
    vector<bool> is_prime(max_num + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= max_num; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= max_num; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX_NUM = 1 << 15; // 2^15
    vector<bool> is_prime = sieve(MAX_NUM);

    int n;
    while (cin >> n && n != 0) {
        int count = 0;
        for (int i = 2; i <= n / 2; ++i) {
            if (is_prime[i] && is_prime[n - i]) {
                ++count;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
