#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> v(n), c(n);
    for(int &x:v)cin >> x;
    for(int &x:c)cin >> x;
    vector<int> dp(1<<n,INT_MIN);
    dp[0]=0;
    for(int i=0;i<(1<<n);i++){
        for(int j=0;j<n;j++){
            if(i&(1<<j)){
                dp[i]=max(dp[i],dp[i^(1<<j)]+v[j]-c[j]);
            }
        }
    }
    cout << *max_element(dp.begin(),dp.end());
}
