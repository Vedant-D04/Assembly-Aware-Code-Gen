#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int minOperations(int n) {
    if (n == 1) return 0;
    if (n == 2) return 1;
    
    vector<int> dp(n + 1, 0);
    dp[1] = 0;
    dp[2] = 1;
    
    for (int i = 3; i <= n; ++i) {
        int minOps = INT_MAX;
        for (int j = 1; j < i; ++j) {
            minOps = min(minOps, dp[j] + dp[i - j]);
        }
        if (i % 2 == 0) {
            minOps = min(minOps, dp[i / 2] + 1);
        }
        if (i % 3 == 0) {
            minOps = min(minOps, dp[i / 3] + 1);
        }
        dp[i] = minOps;
    }
    
    return dp[n];
}

int main() {
    int n;
    while (cin >> n && n != 0) {
        cout << minOperations(n) << endl;
    }
    return 0;
}
