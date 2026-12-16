#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;
int dp[1 << 10];

void init() {
    memset(dp, 0, sizeof(dp));
    dp[0] = 1; // There's one way to have an empty pattern
}

int solve(int mask, int target) {
    if (mask == (1 << 10)) return 0; // No more bits left to consider
    if (dp[mask] != -1) return dp[mask]; // Return cached result if available
    int count = 0;
    for (int i = 0; i < 10; ++i) {
        if ((mask & (1 << i)) == 0 && (target & (1 << i))) {
            count += solve(mask | (1 << i), target ^ (1 << i));
            count %= MOD;
        }
    }
    dp[mask] = count;
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    init();
    int ans = solve(0, k);
    cout << ans << endl;

    return 0;
}
