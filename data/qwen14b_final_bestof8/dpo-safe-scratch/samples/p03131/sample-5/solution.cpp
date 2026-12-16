#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll K,A,B;
    cin >> K >> A >> B;
    
    ll ans = K;
    if(K >= 2 && B > A){
        ll x = K / (A + 1);
        ans += B * x - A * x;
    }
    
    cout << ans << "\n";
}
