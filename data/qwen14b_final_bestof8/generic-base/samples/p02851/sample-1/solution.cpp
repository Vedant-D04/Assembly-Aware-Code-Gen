#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll K;
    cin >> N >> K;
    vector<ll> A(N);
    for (auto &x : A) cin >> x;

    vector<ll> prefix_sum(N + 1);
    for (int i = 0; i < N; ++i) {
        prefix_sum[i + 1] = (prefix_sum[i] + A[i]) % K;
    }

    map<ll, ll> freq;
    ll result = 0;
    for (int i = 0; i <= N; ++i) {
        ll target = (prefix_sum[i] + K * (i + 1)) % K;
        result += freq[target];
        freq[prefix_sum[i]]++;
    }

    cout << result << '\n';
    return 0;
}
