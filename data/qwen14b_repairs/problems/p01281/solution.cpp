#include <cstring>
#include <iostream>
#include <vector>

using namespace std;

int dp[21][21];

int solve(int h, int w) {
    if (h == 0 || w == 0) return 1;
    if (dp[h][w] != -1) return dp[h][w];
    
    int ans = 0;
    if (h >= 2) ans += solve(h-2, w);
    if (w >= 2) ans += solve(h, w-2);
    if (h >= 2 && w >= 2) ans += solve(h-2, w-2);
    
    return dp[h][w] = ans;
}

int main() {
    int h, w;
    while (cin >> h >> w) {
        if (h == 0 && w == 0) break;
        memset(dp, -1, sizeof(dp));
        cout << solve(h, w) << endl;
    }
    return 0;
}
