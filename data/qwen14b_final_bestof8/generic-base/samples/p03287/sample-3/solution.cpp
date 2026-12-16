#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll m;
    cin >> n >> m;
    
    vector<ll> a(n+1);
    for(int i=1;i<=n;i++) cin >> a[i];
    
    vector<ll> prefix_sum(n+1);
    for(int i=1;i<=n;i++) prefix_sum[i] = (prefix_sum[i-1] + a[i]) % m;
    
    map<ll, int> count_mod;
    count_mod[0] = 1;
    
    ll result = 0;
    for(int i=1;i<=n;i++){
        result += count_mod[prefix_sum[i]];
        count_mod[prefix_sum[i]]++;
    }
    
    cout << result;
}
