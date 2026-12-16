#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, K;
    cin >> N >> K;

    vector<ll> A(N);
    for (ll &x : A) cin >> x;

    ll sum = 0;
    vector<ll> prefix_mod(N + 1, 0);
    vector<ll> count(K, 0);
    ll result = 0;

    for (ll i = 0; i < N; ++i) {
        sum += A[i];
        ll mod = (sum % K + K) % K;
        ll target = (mod - (i + 1) + K) % K;
        result += count[target];
        count[mod]++;
    }

    cout << result << '\n';

    return 0;
}
