#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll z, w;
    cin >> n >> z >> w;
    
    vector<ll> a(n);
    for(auto &x: a) cin >> x;
    
    if(n == 1){
        cout << abs(a[0] - w);
        return 0;
    }
    
    ll max_diff = abs(w - a[n-1]);
    for(int i = 1; i < n; ++i){
        max_diff = max(max_diff, abs(a[i] - a[i-1]));
    }
    
    cout << max_diff;
    
    return 0;
}
