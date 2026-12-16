#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll modpow(ll base, ll exp) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    int black_count = 0;
    for (char c : S) {
        if (c == 'B') black_count++;
    }

    if (black_count % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int k = black_count / 2;
    ll result = 1;

    // Calculate the number of ways to choose k pairs from N positions
    for (int i = 1; i <= k; ++i) {
        result = result * (N - i + 1) % MOD;
        result = result * modpow(i, MOD - 2) % MOD;
    }

    cout << result << '\n';
    return 0;
}
