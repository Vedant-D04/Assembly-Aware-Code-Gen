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
    for(auto &x : a) cin >> x;
    
    // Prefix sum array
    vector<ll> prefix_sum(n + 1, 0);
    for(int i = 1; i <= n; ++i){
        prefix_sum[i] = (prefix_sum[i - 1] + a[i - 1]) % k;
    }
    
    // Count occurrences of each remainder
    map<ll, ll> count;
    for(int i = 0; i <= n; ++i){
        count[prefix_sum[i]]++;
    }
    
    ll ans = 0;
    for(auto &p : count){
        ll rem = p.first;
        ll cnt = p.second;
        
        // Number of ways to choose 2 elements from cnt elements
        // This is the number of subarrays ending at any position
        ans += (cnt * (cnt - 1)) / 2;
        
        // If the remainder itself is 0, then all single element subarrays are valid
        if(rem == 0){
            ans += cnt;
        }
    }
    
    cout << ans << "\n";
}
