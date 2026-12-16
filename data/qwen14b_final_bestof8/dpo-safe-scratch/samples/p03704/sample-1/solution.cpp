#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll rev(ll n) {
    ll rn = 0;
    while (n > 0) {
        rn = rn * 10 + (n % 10);
        n /= 10;
    }
    return rn;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll d;
    cin >> d;
    ll ans = 0;
    for(ll i = 1; ; ++i){
        ll r = rev(i);
        if(r - i == d)
            ans ++;
        if(i > 1e9)
            break;
    }
    cout << ans << "\n";
}
