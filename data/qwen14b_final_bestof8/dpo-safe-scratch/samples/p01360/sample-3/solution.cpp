#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    while(cin >> s && s!="#"){
        int n = s.size();
        vector<int> dp(n, 0);
        if(n==1){
            cout << "0\n";
            continue;
        }
        if(s[0]!=s[1]){
            dp[1]=0;
        } else {
            dp[1]=1;
        }
        for(int i=2; i<n; ++i){
            if(s[i]==s[i-1] || s[i]==s[i-2]){
                dp[i] = dp[i-1]+1;
            } else {
                dp[i] = dp[i-1];
            }
        }
        cout << dp[n-1] << "\n";
    }
}
