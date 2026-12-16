#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int MOD = 1000000007;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    int total = 1 << n;
    int ans = 0;
    for(int mask = 1; mask < total; ++mask){
        int xor_sum = 0;
        for(int i = 0; i < n; ++i){
            if(mask & (1 << i)){
                xor_sum ^= a[i];
            }
        }
        if(xor_sum == k){
            int cnt = __builtin_popcount(mask);
            ans = (ans + 1LL * cnt * (cnt - 1) / 2) % MOD;
        }
    }
    cout << ans << '\n';
}
