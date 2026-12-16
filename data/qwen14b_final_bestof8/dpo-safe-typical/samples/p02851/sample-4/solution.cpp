#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll k;
    cin >> n >> k;
    vector<ll> a(n);
    for(int i=0;i<n;i++){
        cin >> a[i];
    }
    vector<ll> s(n+1,0);
    for(int i=0;i<n;i++){
        s[i+1] = (s[i]+a[i])%k;
    }
    map<ll,ll> mp;
    ll ans = 0;
    for(int i=0;i<=n;i++){
        ll need = (s[i]-i+k)%k;
        ans+=mp[need];
        mp[s[i]]++;
    }
    cout << ans;
}
