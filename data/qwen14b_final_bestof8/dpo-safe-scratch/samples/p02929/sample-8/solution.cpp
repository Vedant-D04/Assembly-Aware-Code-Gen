#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 100005;

int n;
string s;
int dp[MAXN][2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> s;
    dp[0][0] = 1;
    for(int i=0;i<2*n;i++){
        int c = s[i] == 'B' ? 0 : 1;
        for(int j=0;j<=n;j++){
            if(j+1 <= n){
                dp[j+1][c^1] = (dp[j+1][c^1] + dp[j][c]) % MOD;
            }
            if(j-1 >= 0){
                dp[j-1][c^1] = (dp[j-1][c^1] + dp[j][c]) % MOD;
            }
        }
    }
    cout << dp[n][1];
}
