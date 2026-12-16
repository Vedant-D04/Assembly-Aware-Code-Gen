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
    for(int i = N - 1; i >= 0; --i){
        int move_t = T[i];
        int move_s = S[i];
        if(move_t == 'L') r = min(r + 1, W + 1);
        if(move_t == 'R') l = max(l - 1, 0);
        if(move_t == 'U') d = min(d + 1, H + 1);
        if(move_t == 'D') u = max(u - 1, 0);
        if(move_s == 'L') l = min(l + 1, W);
        if(move_s == 'R') r = max(r - 1, 1);
        if(move_s == 'U') u = min(u + 1, H);
        if(move_s == 'D') d = max(d - 1, 1);
    }

    if(l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';
}
