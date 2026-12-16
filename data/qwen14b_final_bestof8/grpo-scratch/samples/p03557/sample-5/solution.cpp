#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    
    vector<ll> A(N), B(N), C(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    ll ans = 0;
    
    for(int i = 0; i < N; ++i) {
        ll b = B[i];
        int j = lower_bound(A.begin(), A.end(), b - 1) - A.begin();
        int k = lower_bound(C.begin(), C.end(), b + 1) - C.begin();
        ans += (ll)(i - j) * (ll)(N - k);
    }
    
    cout << ans << endl;
    
    return 0;
}
