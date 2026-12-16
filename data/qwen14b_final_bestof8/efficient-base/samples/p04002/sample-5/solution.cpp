#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100010;
const int MAXJ = 10;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll H, W, N;
    cin >> H >> W >> N;
    
    vector<ll> a(N), b(N);
    for(int i=0;i<N;i++){
        cin >> a[i] >> b[i];
    }
    
    // Count occurrences of each coordinate
    map<ll, ll> ah, bw;
    for(ll x: a){
        ah[x]++;
    }
    for(ll y: b){
        bw[y]++;
    }
    
    // Calculate the number of 3x3 subrectangles containing exactly j black cells
    ll res[MAXJ] = {0};
    for(int j=0;j<=9;j++){
        if(j == 0){
            // No black cells
            res[j] = (H-2)*(W-2) - N;
        } else if(j == 9){
            // All black cells
            res[j] = N >= 9 ? 1 : 0;
        } else {
            // Intermediate cases
            ll count = 0;
            for(int x=1;x<=H-2;x++){
                for(int y=1;y<=W-2;y++){
                    ll black_in_rect = 0;
                    for(int dx=-1;dx<=1;dx++){
                        for(int dy=-1;dy<=1;dy++){
                            if(ah.count(x+dx) && bw.count(y+dy)){
                                black_in_rect++;
                            }
                        }
                    }
                    if(black_in_rect == j){
                        count++;
                    }
                }
            }
            res[j] = count;
        }
    }
    
    for(int j=0;j<MAXJ;j++){
        cout << res[j] << "\n";
    }
    
    return 0;
}
