#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    cin >> s;
    
    int n = s.size();
    vector<int> dp(n, 0);
    
    for(int i = 2; i < n-2; ++i){
        if(s[i] != s[i-1] && s[i] != s[i+1]){
            dp[i] = 1;
        }
    }
    
    for(int i = n-3; i >= 2; --i){
        if(dp[i] == 1){
            dp[i-1] = !dp[i+1];
        }
    }
    
    if(dp[2]){
        cout << "First\n";
    } else {
        cout << "Second\n";
    }
    
    return 0;
}
