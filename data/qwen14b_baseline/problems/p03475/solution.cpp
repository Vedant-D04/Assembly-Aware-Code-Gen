#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> C(N-1), S(N-1), F(N-1);
    for(int i = 0; i < N-1; ++i) {
        cin >> C[i] >> S[i] >> F[i];
    }
    
    vector<int> dp(N, 0);
    
    for(int i = N-2; i >= 0; --i) {
        dp[i] = S[i] + C[i];
        if(dp[i] % F[i] != 0) {
            dp[i] += F[i] - (dp[i] % F[i]);
        }
        dp[i] = min(dp[i], dp[i+1]);
    }
    
    for(int i = 0; i < N; ++i) {
        cout << dp[i] << "\n";
    }
    
    return 0;
}
