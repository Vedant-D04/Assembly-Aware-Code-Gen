#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll L, N;
    cin >> L >> N;
    
    vector<ll> X(N);
    for(int i=0;i<N;++i){
        cin >> X[i];
    }
    
    sort(X.begin(), X.end());
    
    ll ans = 0;
    ll pos = 0;
    bool clockwise = true;
    
    while(true){
        ll dist = -1;
        int idx = -1;
        
        if(clockwise){
            for(int i=0;i<N;++i){
                if(!X[i]) continue;
                if(X[i] > pos){
                    if(dist == -1 || X[i] - pos < dist){
                        dist = X[i] - pos;
                        idx = i;
                    }
                    break;
                }
            }
            if(dist == -1){
                for(int i=0;i<N;++i){
                    if(!X[i]) continue;
                    if(L - pos + X[i] < dist){
                        dist = L - pos + X[i];
                        idx = i;
                    }
                }
            }
        } else {
            for(int i=N-1;i>=0;--i){
                if(!X[i]) continue;
                if(X[i] < pos){
                    if(dist == -1 || pos - X[i] < dist){
                        dist = pos - X[i];
                        idx = i;
                    }
                    break;
                }
            }
            if(dist == -1){
                for(int i=N-1;i>=0;--i){
                    if(!X[i]) continue;
                    if(pos + L - X[i] < dist){
                        dist = pos + L - X[i];
                        idx = i;
                    }
                }
            }
        }
        
        if(dist == -1) break;
        
        ans += dist;
        pos = X[idx];
        X[idx] = 0;
        clockwise = !clockwise;
    }
    
    cout << ans << '\n';
}
