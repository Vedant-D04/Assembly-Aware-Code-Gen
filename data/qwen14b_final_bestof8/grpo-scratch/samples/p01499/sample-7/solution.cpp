#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N, T;
    cin >> N >> T;
    
    vector<int> D(N);
    for(int &d : D) cin >> d;
    
    // dp[i][j] means the number of ways to reach stage i with the last stage being j levels easier than the previous one.
    vector<vector<int>> dp(N + 1, vector<int>(T + 1, 0));
    dp[0][0] = 1;
    
    for(int i = 1; i <= N; ++i) {
        for(int j = 0; j <= T; ++j) {
            for(int k = 0; k <= T; ++k) {
                if(j >= k && D[i - 1] >= D[i - 2]) {
                    dp[i][j] = (dp[i][j] + dp[i - 1][k]) % MOD;
                }
            }
        }
    }
    
    int result = 0;
    for(int j = 0; j <= T; ++j) {
        result = (result + dp[N][j]) % MOD;
    }
    
    cout << result << endl;
    
    return 0;
}
