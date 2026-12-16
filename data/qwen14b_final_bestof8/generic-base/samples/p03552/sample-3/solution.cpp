#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll dp[2005][2005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll Z, W;
    cin >> N >> Z >> W;
    vector<ll> a(N);
    for(auto &x : a) cin >> x;
    
    for(int i = N-1; i >= 0; --i){
        for(int j = 0; j <= i; ++j){
            if(i == N-1){
                dp[i][j] = abs(a[i] - W);
            } else {
                dp[i][j] = max(abs(a[j] - dp[i+1][j+1]), abs(a[i] - dp[i+1][j+1]));
            }
        }
    }
    
    cout << max(abs(a[0] - W), dp[1][1]) << endl;
}
