#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<ll> A(N), B(N), C(N);
    for(int i = 0; i < N; ++i) cin >> A[i];
    for(int i = 0; i < N; ++i) cin >> B[i];
    for(int i = 0; i < N; ++i) cin >> C[i];

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    ll ans = 0;
    for(int i = 0; i < N; ++i) {
        int j = lower_bound(B.begin(), B.end(), A[i] + 1) - B.begin();
        if(j == N) continue;
        int k = lower_bound(C.begin(), C.end(), B[j] + 1) - C.begin();
        if(k == N) continue;
        ans += (N - k);
    }

    cout << ans << '\n';

    return 0;
}
