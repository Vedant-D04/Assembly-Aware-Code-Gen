#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

typedef long long ll;

const int MAXN = 2001;
const ll INF = 1e18;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    ll Z, W;
    cin >> N >> Z >> W;
    vector<ll> a(N);
    for(int i=0;i<N;++i){
        cin >> a[i];
    }

    vector<vector<ll>> dp(2, vector<ll>(N+1, -INF));
    dp[0][N] = abs(Z - W);
    dp[1][N] = abs(Z - W);

    for(int j=N-1;j>=0;--j){
        for(int i=0;i<2;++i){
            ll &cur = dp[i][j];
            cur = -INF;
            ll sum = 0;
            for(int k=1;k<=N-j;++k){
                sum += a[j+k-1];
                if(i==0){ // X's turn: maximize
                    cur = max(cur, abs(sum - W));
                } else { // Y's turn: minimize
                    cur = min(cur, abs(sum - Z));
                }
            }
        }
    }

    cout << dp[0][0] << '\n';

    return 0;
}
