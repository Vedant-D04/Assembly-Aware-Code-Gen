#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    cin >> s;
    int n = s.size();
    vector<int> dp(n+1, 0);
    for(int i = 1; i <= n; ++i){
        if(s[i-1] == 'g'){
            dp[i] = max(dp[i], dp[i-1] + 1);
            if(i > 1 && s[i-2] == 'p'){
                dp[i] = max(dp[i], dp[i-2] + 1);
            }
        }else{
            dp[i] = dp[i-1];
            if(i > 1 && s[i-2] == 'g'){
                dp[i] = max(dp[i], dp[i-2] + 1);
            }
        }
    }
    cout << dp[n] / 2;
}
