#include <iostream>
#include <vector>

using namespace std;

int countSets(int n, int k, int s) {
    vector<vector<int>> dp(k + 1, vector<int>(s + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= n; ++i) {
        for (int j = k; j >= 1; --j) {
            for (int l = s; l >= i; --l) {
                dp[j][l] += dp[j - 1][l - i];
            }
        }
    }

    return dp[k][s];
}

int main() {
    int n, k, s;
    while (cin >> n >> k >> s) {
        if (n == 0 && k == 0 && s == 0) break;
        cout << countSets(n, k, s) << endl;
    }
    return 0;
}
