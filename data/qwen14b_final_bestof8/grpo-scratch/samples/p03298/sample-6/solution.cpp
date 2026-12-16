#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

ll dp[1<<18][1<<18][2];

int main() {
    int N;
    string S;
    cin >> N >> S;
    
    // Initialize dp array
    for (int i = 0; i < (1<<N); ++i) {
        for (int j = 0; j < (1<<N); ++j) {
            dp[i][j][0] = dp[i][j][1] = 0;
        }
    }
    
    // Base case
    dp[0][0][0] = 1;
    
    // Fill the dp table
    for (int mask1 = 0; mask1 < (1<<N); ++mask1) {
        for (int mask2 = 0; mask2 < (1<<N); ++mask2) {
            for (int k = 0; k < N; ++k) {
                if (dp[mask1][mask2][k]) {
                    // Both characters are red
                    if ((mask1 & (1<<k)) == 0 && (mask2 & (1<<(N-1-k))) == 0) {
                        dp[mask1 | (1<<k)][mask2 | (1<<(N-1-k))][k] += dp[mask1][mask2][k];
                    }
                    // Both characters are blue
                    if ((mask1 & (1<<k)) != 0 && (mask2 & (1<<(N-1-k))) != 0) {
                        dp[mask1][mask2][k+1] += dp[mask1][mask2][k];
                    }
                    // One character is red, the other is blue
                    if ((mask1 & (1<<k)) == 0 && (mask2 & (1<<(N-1-k))) != 0) {
                        dp[mask1 | (1<<k)][mask2 & ~(1<<(N-1-k))][k] += dp[mask1][mask2][k];
                    }
                    if ((mask1 & (1<<k)) != 0 && (mask2 & (1<<(N-1-k))) == 0) {
                        dp[mask1 & ~(1<<k)][mask2 | (1<<(N-1-k))][k] += dp[mask1][mask2][k];
                    }
                }
            }
        }
    }
    
    // Sum up all valid configurations
    ll result = 0;
    for (int mask1 = 0; mask1 < (1<<N); ++mask1) {
        for (int mask2 = 0; mask2 < (1<<N); ++mask2) {
            result += dp[mask1][mask2][N];
        }
    }
    
    cout << result << endl;
    
    return 0;
}
