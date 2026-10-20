#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1'000'000'007;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> broken(M);
    for (int i = 0; i < M; ++i) {
        cin >> broken[i];
    }
    
    vector<long long> dp(N + 1, 0);
    dp[0] = 1;
    
    for (int i = 1; i <= N; ++i) {
        bool is_broken = false;
        for (int j = 0; j < M; ++j) {
            if (broken[j] == i) {
                is_broken = true;
                break;
            }
        }
        
        if (!is_broken) {
            dp[i] = dp[i - 1];
            if (i > 1) {
                dp[i] = (dp[i] + dp[i - 2]) % MOD;
            }
        }
    }
    
    cout << dp[N] << endl;
    
    return 0;
}
