#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

constexpr int MAXN = 32768; // 2^15
vector<bool> is_prime(MAXN, true);

void sieve_of_eratosthenes() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= sqrt(MAXN); ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j < MAXN; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve_of_eratosthenes();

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
