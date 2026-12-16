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
    for (auto &a : A) cin >> a;

    // prefix sum modulo K
    vector<ll> prefix_mod(N + 1);
    for (int i = 1; i <= N; ++i) {
        prefix_mod[i] = (prefix_mod[i - 1] + A[i - 1]) % K;
    }

    // count the number of valid subsequences
    map<ll, int> count;
    ll result = 0;
    for (int i = 0; i <= N; ++i) {
        ll target = (prefix_mod[i] + K - i) % K;
        result += count[target];
        count[prefix_mod[i]]++;
    }

    cout << result << '\n';
    return 0;
}
