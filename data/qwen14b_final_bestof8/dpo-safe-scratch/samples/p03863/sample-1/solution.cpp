#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    cin >> s;
    int n = s.size();
    if(n == 3){
        cout << "Second\n";
        return 0;
    }
    vector<int> dp(n+1, 0);
    for(int i = 4; i <= n; i++){
        dp[i] = (i-2) - dp[i-2];
    }
    if(dp[n] > 0){
        cout << "First\n";
    }else{
        cout << "Second\n";
    }
}
