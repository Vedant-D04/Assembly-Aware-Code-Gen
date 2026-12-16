#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, K;
    cin >> N >> K;

    vector<ll> A(N);
    for (ll &a : A) cin >> a;

    vector<ll> prefix_sum_mod(N + 1);
    for (ll i = 1; i <= N; ++i) {
        prefix_sum_mod[i] = (prefix_sum_mod[i - 1] + A[i - 1]) % K;
    }

    unordered_map<ll, ll> count_mod;
    count_mod[0] = 1;
    ll result = 0;

    for (ll i = 1; i <= N; ++i) {
        ll current_mod = prefix_sum_mod[i];
        ll target_mod = (current_mod - i + K) % K;
        if (count_mod.find(target_mod) != count_mod.end()) {
            result += count_mod[target_mod];
        }
        count_mod[current_mod]++;
    }

    cout << result << '\n';

    return 0;
}
