#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<ll> A(N);
    vector<ll> B(N);

    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }

    ll total_sum = accumulate(A.begin(), A.end(), 0LL);
    ll required_sum = accumulate(B.begin(), B.end(), 0LL);

    if (total_sum < required_sum) {
        cout << -1 << '\n';
        return 0;
    }

    vector<ll> diff(N);
    for (int i = 0; i < N; ++i) {
        diff[i] = max(0LL, B[i] - A[i]);
    }

    sort(diff.begin(), diff.end());

    ll extra_sum = total_sum - required_sum;
    int changes = 0;

    for (int i = 0; i < N && extra_sum > 0; ++i) {
        if (diff[i] == 0) continue;
        ll to_use = min(extra_sum, diff[i]);
        extra_sum -= to_use;
        changes++;
    }

    if (extra_sum != 0) {
        cout << -1 << '\n';
    } else {
        cout << changes << '\n';
    }

    return 0;
}
