#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<long long> a(n), b(n);
    for(auto &x: a) cin >> x;
    for(auto &x: b) cin >> x;
    long long sum_a = accumulate(a.begin(), a.end(), 0LL);
    long long sum_b = accumulate(b.begin(), b.end(), 0LL);
    if(sum_a < sum_b){
        cout << -1;
        return 0;
    }
    vector<pair<long long, long long>> diff;
    for(int i=0; i<n; ++i){
        if(a[i] > b[i]){
            diff.emplace_back(a[i]-b[i], b[i]);
        }
    }
    sort(diff.rbegin(), diff.rend());
    long long sum_diff = 0;
    int ans = 0;
    for(auto &[d, v]: diff){
        sum_diff += d;
        ++ans;
        if(sum_diff >= sum_a - sum_b){
            break;
        }
    }
    if(sum_diff < sum_a - sum_b){
        cout << -1;
    }else{
        cout << ans;
    }
}
