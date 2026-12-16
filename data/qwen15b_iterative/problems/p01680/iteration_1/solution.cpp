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

bool check(int mask, int a, int b) {
    return ((mask >> (a - 1)) & 1) && ((mask >> (b - 1)) & 1);
}

int dfs(int mask, vector<vector<int>>& pairs) {
    if (dp[mask] != -1)
        return dp[mask];
    
    int ans = 0;
    for (auto& p : pairs) {
        if (!check(mask, p[0], p[1]))
            continue;
        
        int new_mask = mask ^ (1 << (p[0] - 1)) ^ (1 << (p[1] - 1));
        ans += dfs(new_mask, pairs);
        ans %= MOD;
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
        
        vector<vector<int>> pairs(M);
        for (int i = 0; i < M; ++i) {
            cin >> pairs[i][0] >> pairs[i][1];
        }
        
        cout << dfs(0, pairs) << endl;
    }
    
    return 0;
}
