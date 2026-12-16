#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll H,W,N;
    cin >> H >> W >> N;
    
    vector<pair<ll,ll>> points(N);
    for(int i=0;i<N;i++){
        cin >> points[i].first >> points[i].second;
    }
    
    sort(points.begin(),points.end());
    
    vector<ll> ans(10,0);
    
    for(ll i=0;i<H-2;i++){
        for(ll j=0;j<W-2;j++){
            ll cnt = 0;
            for(int k=0;k<N;k++){
                if(points[k].first >= i+1 && points[k].first <= i+3 && points[k].second >= j+1 && points[k].second <= j+3){
                    cnt++;
                }
            }
            ans[cnt]++;
        }
    }
    
    for(int i=0;i<10;i++){
        cout << ans[i] << "\n";
    }
    
    return 0;
}
