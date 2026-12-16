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
    
    for(int i = N - 1; i >= 0; i -= 4){
        // Process 4 iterations at a time
        if(i >= 0){
            if(T[i] == 'L') r = min(r + 1, W + 1);
            if(T[i] == 'R') l = max(l - 1, 0);
            if(T[i] == 'U') d = min(d + 1, H + 1);
            if(T[i] == 'D') u = max(u - 1, 0);
            
            if(S[i] == 'L') l = min(l + 1, W);
            if(S[i] == 'R') r = max(r - 1, 1);
            if(S[i] == 'U') u = min(u + 1, H);
            if(S[i] == 'D') d = max(d - 1, 1);
        }
        
        if(i - 1 >= 0){
            if(T[i - 1] == 'L') r = min(r + 1, W + 1);
            if(T[i - 1] == 'R') l = max(l - 1, 0);
            if(T[i - 1] == 'U') d = min(d + 1, H + 1);
            if(T[i - 1] == 'D') u = max(u - 1, 0);
            
            if(S[i - 1] == 'L') l = min(l + 1, W);
            if(S[i - 1] == 'R') r = max(r - 1, 1);
            if(S[i - 1] == 'U') u = min(u + 1, H);
            if(S[i - 1] == 'D') d = max(d - 1, 1);
        }
        
        if(i - 2 >= 0){
            if(T[i - 2] == 'L') r = min(r + 1, W + 1);
            if(T[i - 2] == 'R') l = max(l - 1, 0);
            if(T[i - 2] == 'U') d = min(d + 1, H + 1);
            if(T[i - 2] == 'D') u = max(u - 1, 0);
            
            if(S[i - 2] == 'L') l = min(l + 1, W);
            if(S[i - 2] == 'R') r = max(r - 1, 1);
            if(S[i - 2] == 'U') u = min(u + 1, H);
            if(S[i - 2] == 'D') d = max(d - 1, 1);
        }
        
        if(i - 3 >= 0){
            if(T[i - 3] == 'L') r = min(r + 1, W + 1);
            if(T[i - 3] == 'R') l = max(l - 1, 0);
            if(T[i - 3] == 'U') d = min(d + 1, H + 1);
            if(T[i - 3] == 'D') u = max(u - 1, 0);
            
            if(S[i - 3] == 'L') l = min(l + 1, W);
            if(S[i - 3] == 'R') r = max(r - 1, 1);
            if(S[i - 3] == 'U') u = min(u + 1, H);
            if(S[i - 3] == 'D') d = max(d - 1, 1);
        }
    }
    
    if(l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';
}
