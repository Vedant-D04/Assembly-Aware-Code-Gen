#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<pair<int, int>> v(n);
    for(int i = 0; i < n; i++) cin >> v[i].first >> v[i].second;
    sort(v.begin(), v.end(), [&](auto &lhs, auto &rhs){
        return lhs.first + lhs.second < rhs.first + rhs.second;
    });
    ll sum = 0;
    int ans = 0;
    for(auto &p : v){
        if(sum <= p.first){
            sum += p.second;
            ans++;
        }
    }
    cout << ans;
}
