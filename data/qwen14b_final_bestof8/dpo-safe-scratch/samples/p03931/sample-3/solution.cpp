#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
int a[105];

int main(){
    int n,k;
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++)scanf("%d",&a[i]);
    vector<int> dp(1<<n);
    dp[0] = 1;
    for(int i=1;i<(1<<n);i++){
        int c = __builtin_popcount(i);
        for(int j=0;j<n;j++){
            if(i&(1<<j)){
                dp[i] += dp[i^(1<<j)];
                if(c%2==1){
                    dp[i] -= dp[i^(1<<j)^(1<<(n+31-a[j]))];
                }
                dp[i] %= MOD;
                if(dp[i]<0)dp[i] += MOD;
            }
        }
    }
    printf("%d\n",dp[(1<<n)-1] - dp[(1<<n)-1-(1<<k)] + MOD);
}
