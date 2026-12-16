#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    long long e,t;
    cin >> n >> e >> t;
    vector<long long> v(n);
    for(auto &x:v) cin >> x;
    long long ans = 0;
    for(int i=0;i<n;++i){
        ans += max(0LL, (v[i] - ans - 1)/t);
    }
    ans += e;
    cout << ans;
}
