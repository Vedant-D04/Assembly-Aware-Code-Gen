#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll modpow(ll base, ll exp) {
    ll result = 1;
    for (; exp; exp >>= 1) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    vector<int> prefix_sum(2 * N + 1);
    for (int i = 0; i < 2 * N; ++i) {
        prefix_sum[i + 1] = prefix_sum[i] + (S[i] == 'B');
    }

    ll total_black = prefix_sum[2 * N];
    if (total_black % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    ll k = total_black / 2;
    ll ans = 1;

    for (int i = 1; i <= N; ++i) {
        int left = prefix_sum[i];
        int right = prefix_sum[2 * N] - prefix_sum[i - 1] - left;
        if (left > k || right > k) {
            cout << 0 << endl;
            return 0;
        }
        ans = ans * modpow(2, left + right - k) % MOD;
    }

    cout << ans << endl;
    return 0;
}
