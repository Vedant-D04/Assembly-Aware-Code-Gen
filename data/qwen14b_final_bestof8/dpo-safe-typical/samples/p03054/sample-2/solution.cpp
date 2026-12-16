#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(0);
    
    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;
    
    int l = 0, r = W + 1, u = 0, d = H + 1;
    
    for(int i = N - 1; i >= 0; i -= 4) {
        // Handle the last few iterations if N is not a multiple of 4
        if(i >= 0) {
            int ti = T[i] - 'A';
            int si = S[i] - 'A';
            
            if(ti == 0) r = min(r + 1, W + 1);
            if(ti == 1) l = max(l - 1, 0);
            if(ti == 2) d = min(d + 1, H + 1);
            if(ti == 3) u = max(u - 1, 0);
            
            if(si == 0) l = min(l + 1, W);
            if(si == 1) r = max(r - 1, 1);
            if(si == 2) u = min(u + 1, H);
            if(si == 3) d = max(d - 1, 1);
        }
        
        if(i >= 1) {
            int ti = T[i - 1] - 'A';
            int si = S[i - 1] - 'A';
            
            if(ti == 0) r = min(r + 1, W + 1);
            if(ti == 1) l = max(l - 1, 0);
            if(ti == 2) d = min(d + 1, H + 1);
            if(ti == 3) u = max(u - 1, 0);
            
            if(si == 0) l = min(l + 1, W);
            if(si == 1) r = max(r - 1, 1);
            if(si == 2) u = min(u + 1, H);
            if(si == 3) d = max(d - 1, 1);
        }
        
        if(i >= 2) {
            int ti = T[i - 2] - 'A';
            int si = S[i - 2] - 'A';
            
            if(ti == 0) r = min(r + 1, W + 1);
            if(ti == 1) l = max(l - 1, 0);
            if(ti == 2) d = min(d + 1, H + 1);
            if(ti == 3) u = max(u - 1, 0);
            
            if(si == 0) l = min(l + 1, W);
            if(si == 1) r = max(r - 1, 1);
            if(si == 2) u = min(u + 1, H);
            if(si == 3) d = max(d - 1, 1);
        }
        
        if(i >= 3) {
            int ti = T[i - 3] - 'A';
            int si = S[i - 3] - 'A';
            
            if(ti == 0) r = min(r + 1, W + 1);
            if(ti == 1) l = max(l - 1, 0);
            if(ti == 2) d = min(d + 1, H + 1);
            if(ti == 3) u = max(u - 1, 0);
            
            if(si == 0) l = min(l + 1, W);
            if(si == 1) r = max(r - 1, 1);
            if(si == 2) u = min(u + 1, H);
            if(si == 3) d = max(d - 1, 1);
        }
    }
    
    if(l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';
}
