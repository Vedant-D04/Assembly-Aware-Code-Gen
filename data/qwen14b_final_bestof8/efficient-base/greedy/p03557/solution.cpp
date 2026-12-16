#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<ll> A(N), B(N), C(N);
    for(auto &x : A) cin >> x;
    for(auto &x : B) cin >> x;
    for(auto &x : C) cin >> x;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    ll ans = 0;
    for(int i = 0; i < N; ++i){
        int j = upper_bound(B.begin(), B.end(), A[i]) - B.begin();
        int k = upper_bound(C.begin(), C.end(), B[j]) - C.begin();
        ans += (ll)(N - j) * (N - k);
    }

    cout << ans << '\n';
}
