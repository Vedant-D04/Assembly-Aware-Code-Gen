#include <bits/stdc++.h>
using namespace std;

#define ll long long

struct BIT {
    vector<ll> bit;
    int n;

    BIT(int n) : n(n) {
        bit.assign(n + 1, 0);
    }

    void update(int idx, int val) {
        while (idx <= n) {
            bit[idx] += val;
            idx += idx & -idx;
        }
    }

    ll query(int idx) {
        ll sum = 0;
        while (idx > 0) {
            sum += bit[idx];
            idx -= idx & -idx;
        }
        return sum;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<int> a(N);
    for(auto &x: a) cin >> x;

    map<int, int> compress;
    for(auto x: a) compress[x] = 0;
    int idx = 1;
    for(auto &p: compress) p.second = idx++;

    BIT bit(N+1);
    vector<int> medians;

    for(int i=0;i<N;i++){
        int x = compress[a[i]];
        bit.update(x, 1);
        int cnt = (i+1)*(i+2)/2;
        int k = (cnt+1)/2;
        int lo = 1, hi = N;
        while(lo < hi){
            int mid = (lo + hi)/2;
            if(bit.query(mid) >= k) hi = mid;
            else lo = mid + 1;
        }
        medians.push_back(lo);
    }

    sort(medians.begin(), medians.end());
    int ans = medians[medians.size()/2];
    cout << ans << '\n';

    return 0;
}
