#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 30005;
int primes[MAXN];
bool is_prime[MAXN];

void sieve(int n) {
    fill(is_prime, is_prime + n, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= n; j += i)
                is_prime[j] = false;
        }
    }
    int cnt = 0;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i])
            primes[cnt++] = i;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    sieve(MAXN);

    vector<int> dp(MAXN, 0);
    for (int i = 0; i < MAXN; ++i) {
        for (int j = 0; j < i; ++j) {
            if (is_prime[i - j] && is_prime[j]) {
                dp[i] += dp[j];
            }
        }
    }

    int t;
    while (cin >> t && t != 0) {
        cout << dp[t] << '\n';
    }

    return 0;
}
