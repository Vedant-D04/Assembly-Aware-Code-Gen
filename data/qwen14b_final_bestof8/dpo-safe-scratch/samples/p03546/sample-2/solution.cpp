#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200 + 5;
const int INF = 1e9 + 7;

int H, W;
ll c[10][10];
int A[MAXN][MAXN];

int main(){
    cin >> H >> W;
    for(int i = 0; i < 10; ++i){
        for(int j = 0; j < 10; ++j){
            cin >> c[i][j];
        }
    }
    for(int i = 1; i <= H; ++i){
        for(int j = 1; j <= W; ++j){
            cin >> A[i][j];
        }
    }
    ll dp[1 << 10][10];
    memset(dp, INF, sizeof(dp));
    for(int i = 0; i < 10; ++i){
        dp[1 << i][i] = 0;
    }
    for(int mask = 0; mask < (1 << 10); ++mask){
        for(int i = 0; i < 10; ++i){
            if(mask & (1 << i)){
                for(int j = 0; j < 10; ++j){
                    if(mask & (1 << j)){
                        ll new_mask = mask ^ (1 << i);
                        dp[new_mask][j] = min(dp[new_mask][j], dp[mask][i] + c[i][j]);
                    }
                }
            }
        }
    }
    ll ans = INF;
    for(int i = 1; i <= H; ++i){
        for(int j = 1; j <= W; ++j){
            if(A[i][j] != -1){
                int x = A[i][j];
                for(int mask = 0; mask < (1 << 10); ++mask){
                    int y = 0;
                    for(int k = 0; k < 10; ++k){
                        if(mask & (1 << k)){
                            y = k;
                            break;
                        }
                    }
                    ans = min(ans, dp[mask][x] + c[y][1]);
                }
            }
        }
    }
    cout << ans << endl;
    return 0;
}
