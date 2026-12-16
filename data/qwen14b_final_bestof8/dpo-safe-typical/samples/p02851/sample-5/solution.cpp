#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for(int i=0;i<n;++i) cin >> a[i];
    
    vector<ll> s(n+1,0);
    ll sum = 0;
    for(int i=0;i<n;++i){
        sum += a[i];
        s[i+1] = (sum - i) % k;
    }
    
    unordered_map<int,int> mp;
    ll ans = 0;
    for(int i=0;i<=n;++i){
        if(i-k >= 0) mp[s[i-k]]--;
        ans += mp[s[i]];
        mp[s[i]]++;
    }
    
    cout << ans << '\n';
}
