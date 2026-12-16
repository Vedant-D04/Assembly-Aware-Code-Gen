#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;

    int l = max(1, sx - 1);
    int r = min(W, sx + 1);
    int u = max(1, sy - 1);
    int d = min(H, sy + 1);

    for(int i = N - 1; i >= 0; --i) {
        switch(T[i]) {
            case 'L': if(r != 1) r = min(r + 1, W); break;
            case 'R': if(l != W) l = max(l - 1, 1); break;
            case 'U': if(d != 1) d = min(d + 1, H); break;
            case 'D': if(u != H) u = max(u - 1, 1); break;
        }
        switch(S[i]) {
            case 'L': l = min(l + 1, W); break;
            case 'R': r = max(r - 1, 1); break;
            case 'U': u = min(u + 1, H); break;
            case 'D': d = max(d - 1, 1); break;
        }
    }

    if(l < sx && sx < r && u < sy && sy < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    return 0;
}
