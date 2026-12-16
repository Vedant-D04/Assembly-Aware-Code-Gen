#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n), b(n), c(n);
    for(auto &x:a) cin >> x;
    for(auto &x:b) cin >> x;
    for(auto &x:c) cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());
    long long ans = 0;
    for(int i=0;i<n;i++){
        int ai = a[i];
        auto it1 = upper_bound(b.begin(), b.end(), ai);
        auto it2 = upper_bound(c.begin(), c.end(), *it1);
        if(it2!=c.end()){
            ans += distance(it1, b.end())*distance(it2, c.end());
        }
    }
    cout << ans;
}
