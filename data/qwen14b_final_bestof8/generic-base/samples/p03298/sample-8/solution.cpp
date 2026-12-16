#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    string S;
    cin >> S;
    int len = 2 * N;
    vector<ull> dp(1 << len);
    dp[0] = 1;
    for(int mask = 1; mask < (1 << len); ++mask){
        int cnt = __builtin_popcount(mask);
        if(cnt > len / 2) continue;
        int i = __builtin_ctz(mask);
        int j = len - 1 - i;
        if((mask & (1 << j)) == 0 && S[i] == S[j]){
            dp[mask] += dp[mask ^ (1 << i) ^ (1 << j)];
        }
    }
    ull ans = 0;
    for(int mask = 0; mask < (1 << len); ++mask){
        if(__builtin_popcount(mask) == len / 2){
            ans += dp[mask];
        }
    }
    cout << ans << '\n';
}
