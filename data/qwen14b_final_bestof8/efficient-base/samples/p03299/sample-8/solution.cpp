#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y % 2) p = (p * x) % MOD;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    vector<ll> dp(N, 1);
    for (int i = 1; i < N; ++i) {
        int min_h = min(h[i], h[i - 1]);
        dp[i] = power(4, min_h - 1) * dp[i - 1] % MOD;
    }

    cout << dp[N - 1] << '\n';
    return 0;
}
