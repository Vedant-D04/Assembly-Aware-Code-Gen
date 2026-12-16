#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<ll> A(N), B(N), C(N);
    for (ll &a : A) cin >> a;
    for (ll &b : B) cin >> b;
    for (ll &c : C) cin >> c;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    ll ans = 0;
    for (int i = 0, j = 0, k = 0; i < N; ++i) {
        while (j < N && B[j] <= A[i]) ++j;
        while (k < N && C[k] <= B[j]) ++k;
        if (j < N && k < N) ans += N - k;
    }

    cout << ans << '\n';
}
