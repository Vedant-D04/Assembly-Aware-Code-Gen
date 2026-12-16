#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MAXM = (1 << MAXN);

ll dp[MAXM][MAXM];
string s;
int n;

ll solve() {
    for (int mask1 = 0; mask1 < (1 << n); ++mask1) {
        for (int mask2 = 0; mask2 < (1 << n); ++mask2) {
            bool valid = true;
            int pos1 = 0, pos2 = n - 1;
            for (int i = 0; i < n; ++i) {
                if ((mask1 & (1 << i)) && (mask2 & (1 << i))) {
                    if (s[pos1] != s[pos2]) {
                        valid = false;
                        break;
                    }
                    pos1++;
                    pos2--;
                } else if (mask1 & (1 << i)) {
                    pos1++;
                } else if (mask2 & (1 << i)) {
                    pos2--;
                }
            }
            if (valid) {
                dp[mask1][mask2] = 1;
            }
        }
    }

    for (int k = 0; k < (1 << n); ++k) {
        for (int i = 0; i < (1 << n); ++i) {
            for (int j = 0; j < (1 << n); ++j) {
                dp[i][j] += dp[i][k] * dp[k][j];
            }
        }
    }

    return dp[0][(1 << n) - 1];
}

int main() {
    cin >> n >> s;
    cout << solve() << endl;
    return 0;
}
