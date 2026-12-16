#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll power(ll x, ll y) {
    ll res = 1;
    x = x % MOD;
    while (y > 0) {
        if (y & 1)
            res = (res * x) % MOD;
        y = y >> 1;
        x = (x * x) % MOD;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &x : a) cin >> x;
    
    sort(a.begin(), a.end());
    int total_ways = 0;
    
    for (int i = 1; i < (1 << n); ++i) {
        int xor_sum = 0;
        bool valid = true;
        for (int j = 0; j < n; ++j) {
            if (i & (1 << j)) {
                xor_sum ^= a[j];
                if (xor_sum == k) break;
            }
        }
        if (xor_sum == k) {
            int cnt = __builtin_popcount(i);
            total_ways = (total_ways + power(2, cnt - 1)) % MOD;
        }
    }
    
    cout << total_ways;
    return 0;
}
