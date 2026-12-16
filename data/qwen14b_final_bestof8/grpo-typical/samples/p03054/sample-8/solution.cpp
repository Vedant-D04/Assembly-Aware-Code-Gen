#include <bits/stdc++.h>
using namespace std;

int main(){
    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;
    
    int l = 0, r = W + 1, u = 0, d = H + 1;
    
    for(int i = N - 1; i >= 0; --i){
        char t = T[i], s = S[i];
        
        // Update boundaries based on Aoki's move (T)
        if(t == 'L' && r != 1) r = min(r + 1, W + 1);
        if(t == 'R' && l != W) l = max(l - 1, 0);
        if(t == 'U' && d != 1) d = min(d + 1, H + 1);
        if(t == 'D' && u != H) u = max(u - 1, 0);
        
        // Update boundaries based on Takahashi's move (S)
        if(s == 'L') l = min(l + 1, W);
        if(s == 'R') r = max(r - 1, 1);
        if(s == 'U') u = min(u + 1, H);
        if(s == 'D') d = max(d - 1, 1);
    }
    
    if(l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';
}
