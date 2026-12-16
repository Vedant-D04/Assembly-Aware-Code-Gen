#include <iostream>
#include <vector>
#include <string>
using namespace std;

typedef long long ll;

ll dp[19][1<<18][1<<18];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    cin >> N >> S;
    int len = 2*N;
    for(int i=0;i<=N;++i){
        for(int mask1=0;mask1<(1<<N);++mask1){
            for(int mask2=0;mask2<(1<<N);++mask2){
                dp[i][mask1][mask2] = 0;
            }
        }
    }
    dp[0][0][0] = 1;
    for(int i=0;i<N;++i){
        for(int j=0;j<(1<<i);++j){
            for(int k=0;k<(1<<i);++k){
                if(dp[i][j][k] == 0) continue;
                for(int l=0;l<2;++l){
                    for(int m=0;m<2;++m){
                        int nmask1 = (j << 1) | l;
                        int nmask2 = (k << 1) | m;
                        if(S[i] == S[len-1-i] || (S[i] - 'a') == l && (S[len-1-i] - 'a') == m){
                            dp[i+1][nmask1][nmask2] += dp[i][j][k];
                        }
                    }
                }
            }
        }
    }
    ll ans = 0;
    for(int mask1=0;mask1<(1<<N);++mask1){
        for(int mask2=0;mask2<(1<<N);++mask2){
            ans += dp[N][mask1][mask2];
        }
    }
    cout << ans << '\n';
    return 0;
}
