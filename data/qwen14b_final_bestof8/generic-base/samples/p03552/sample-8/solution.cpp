#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, Z, W;
    cin >> N >> Z >> W;
    
    vector<int> A(N+1);
    for(int i=1; i<=N; ++i)
        cin >> A[i];
    
    if(N == 1){
        cout << abs(A[1] - W);
        return 0;
    }
    
    vector<int> dp(N+1, 0);
    
    // Base case
    dp[N-1] = abs(A[N] - W);
    
    // Fill the DP table from back to front
    for(int i=N-2; i>=0; --i){
        dp[i] = max(abs(A[i+1] - W), abs(A[i+1] - dp[i+1]));
    }
    
    cout << dp[0];
}
