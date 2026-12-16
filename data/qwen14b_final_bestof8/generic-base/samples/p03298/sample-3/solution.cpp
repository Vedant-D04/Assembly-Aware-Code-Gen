#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const int MAXN = 18;

ull dp[1 << (MAXN * 2)];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    int len = 2 * N;
    
    dp[0] = 1;
    for (int i = 0; i < len; ++i) {
        for (int mask = (1 << len) - 1; mask >= 0; --mask) {
            if (mask & (1 << i)) {
                int j = len - 1 - i;
                if ((mask & (1 << j)) == 0 && S[i] == S[j]) {
                    dp[mask ^ (1 << i)] += dp[mask];
                }
            }
        }
    }
    
    cout << dp[(1 << len) - 1] << endl;
    
    return 0;
}
