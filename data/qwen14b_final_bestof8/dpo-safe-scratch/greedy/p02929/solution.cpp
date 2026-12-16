#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll modpow(ll base, ll exp) {
    ll res = 1;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    string s;
    cin >> n >> s;
    vector<int> b(n), w(n);
    for(int i=0;i<n;i++){
        if(s[i]=='B')b[i]=1;
        else w[i]=1;
    }
    vector<ll> dp(n+1,0);
    dp[0]=1;
    for(int i=0;i<n;i++){
        vector<ll> ndp(n+1,0);
        for(int j=0;j<=i;j++){
            if(b[i]){
                if(j==0){
                    ndp[j+1]+=dp[j];
                    ndp[j+1]%=MOD;
                }else{
                    ndp[j-1]+=dp[j];
                    ndp[j-1]%=MOD;
                    ndp[j+1]+=dp[j];
                    ndp[j+1]%=MOD;
                }
            }else{
                if(j==0){
                    ndp[j+1]+=dp[j]*2;
                    ndp[j+1]%=MOD;
                }else{
                    ndp[j-1]+=dp[j];
                    ndp[j-1]%=MOD;
                    ndp[j+1]+=dp[j]*2;
                    ndp[j+1]%=MOD;
                }
            }
        }
        dp=ndp;
    }
    cout << dp[n] << "\n";
}
