#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll L, N;
    cin >> L >> N;
    vector<ll> X(N);
    for(int i=0;i<N;++i){
        cin >> X[i];
    }
    sort(X.begin(), X.end());
    
    ll ans = 0;
    // from 0 to first
    ans += X[0];
    // from last to L
    ans += L - X[N-1];
    
    for(int i=1;i<N;++i){
        ans += abs(X[i] - X[i-1]);
    }
    
    cout << ans;
}
