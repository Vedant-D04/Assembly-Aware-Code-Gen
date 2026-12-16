#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

const int MOD = 1'000'000'007;
int dp[1 << 10];

void init() {
    memset(dp, 0, sizeof(dp));
    dp[0] = 1;
}

int solve(int mask, vector<pair<int, int>>& pairs) {
    if (dp[mask] != -1)
        return dp[mask];
    
    int ans = 0;
    for (auto& p : pairs) {
        if ((mask & (1 << (p.first - 1))) == 0 && (mask & (1 << (p.second - 1))) == 0) {
            ans += solve(mask | (1 << (p.first - 1)), pairs);
            ans %= MOD;
            ans += solve(mask | (1 << (p.second - 1)), pairs);
            ans %= MOD;
        }
    }
    
    return dp[mask] = ans;
}

int main() {
    init();
    
    while (true) {
        int N, M;
        cin >> N >> M;
        
        if (N == 0 && M == 0)
            break;
        
        vector<pair<int, int>> pairs(M);
        for (int i = 0; i < M; ++i) {
            cin >> pairs[i].first >> pairs[i].second;
        }
        
        cout << solve(0, pairs) << endl;
    }
    
    return 0;
}
