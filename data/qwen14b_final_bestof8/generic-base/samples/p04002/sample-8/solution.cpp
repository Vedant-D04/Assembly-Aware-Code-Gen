#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;
const int MAXJ = 10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<ll, ll>> painted(N);
    for(int i=0; i<N; ++i){
        cin >> painted[i].first >> painted[i].second;
    }
    
    sort(painted.begin(), painted.end());
    
    ll ans[MAXJ] = {0};
    
    for(ll i=0; i<=H-3; ++i){
        for(ll j=0; j<=W-3; ++j){
            int cnt = 0;
            for(int k=0; k<9; ++k){
                if(binary_search(painted.begin(), painted.end(), make_pair(i+k/3+1, j+k%3+1))){
                    cnt++;
                }
            }
            ans[cnt]++;
        }
    }
    
    for(int j=0; j<MAXJ; ++j){
        cout << ans[j] << "\n";
    }
    
    return 0;
}
