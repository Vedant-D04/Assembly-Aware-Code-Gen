#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll a, b;
    cin >> a >> b;
    ll g = gcd(a, b);
    int ans = 0;
    for(ll i=1;i*i<=g;i++){
        if(g%i==0){
            ans++;
            if(i!=g/i) ans++;
        }
    }
    cout << ans;
}
