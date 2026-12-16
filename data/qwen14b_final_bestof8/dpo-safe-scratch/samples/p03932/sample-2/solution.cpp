#include <bits/stdc++.h>
using namespace std;

int main(){
    int h,w;
    cin>>h>>w;
    vector<vector<int>> a(h,vector<int>(w));
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            cin>>a[i][j];
        }
    }
    if(h==1){
        long long ans=0;
        for(int j=0;j<w;j++){
            ans+=a[0][j];
        }
        cout<<ans<<endl;
        return 0;
    }
    if(w==1){
        long long ans=0;
        for(int i=0;i<h;i++){
            ans+=a[i][0];
        }
        cout<<ans<<endl;
        return 0;
    }
    const long long inf=1e18;
    vector<vector<long long>> dp(2,vector<long long>(w,inf));
    dp[0][0]=a[0][0];
    for(int i=1;i<h;i++){
        dp[i%2][0]=dp[(i-1)%2][0]+a[i][0];
    }
    for(int j=1;j<w;j++){
        dp[0][j]=dp[0][j-1]+a[0][j];
    }
    for(int i=1;i<h;i++){
        for(int j=1;j<w;j++){
            dp[i%2][j]=min(dp[(i-1)%2][j],dp[i%2][j-1])+a[i][j];
        }
    }
    cout<<(dp[(h-1)%2][w-1]-a[0][0])<<endl;
}
