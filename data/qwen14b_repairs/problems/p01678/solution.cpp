#include <cstring>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int dp[51][10][10][2];

int solve(const string &a, const string &b, const string &c, int pos, int carry, int last_a, int last_b) {
    if (pos == a.size()) {
        return carry == 0;
    }
    if (dp[pos][carry][last_a][last_b] != -1) {
        return dp[pos][carry][last_a][last_b];
    }
    int res = 0;
    for (int i = 0; i <= 9; ++i) {
        for (int j = 0; j <= 9; ++j) {
            int sum = i + j + carry;
            int digit_c = c[pos] == '?' ? 9 : c[pos] - '0';
            if (sum % 10 == digit_c) {
                int new_carry = sum / 10;
                int new_last_a = a[pos] == '?' ? i : a[pos] - '0';
                int new_last_b = b[pos] == '?' ? j : b[pos] - '0';
                res = (res + solve(a, b, c, pos + 1, new_carry, new_last_a, new_last_b)) % MOD;
            }
        }
    }
    return dp[pos][carry][last_a][last_b] = res;
}

int main() {
    string a, b, c;
    while (cin >> a >> b >> c) {
        if (a == "0") break;
        memset(dp, -1, sizeof(dp));
        cout << solve(a, b, c, 0, 0, 0, 0) << endl;
    }
    return 0;
}
