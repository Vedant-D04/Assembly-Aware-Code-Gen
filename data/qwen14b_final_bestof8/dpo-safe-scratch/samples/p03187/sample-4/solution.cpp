#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll L, N;
    cin >> L >> N;
    vector<ll> X(N);
    for(int i=0;i<N;i++) cin >> X[i];
    X.push_back(L);
    sort(X.begin(), X.end());
    ll ans = 0;
    ll last = 0;
    for(int i=0;i<N;i++){
        ans += max(X[i] - last, L - X[i] + last);
        last = X[i];
    }
    cout << ans << "\n";
    return 0;
}
