#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;

    int l = 0, r = W + 1, u = 0, d = H + 1;

    for (int i = N - 1; i >= 0; --i) {
        // Process Aoki's move
        switch (T[i]) {
            case 'L': if (r != 1) r = min(r + 1, W + 1); break;
            case 'R': if (l != W) l = max(l - 1, 0); break;
            case 'U': if (d != 1) d = min(d + 1, H + 1); break;
            case 'D': if (u != H) u = max(u - 1, 0); break;
        }

        // Process Takahashi's move
        switch (S[i]) {
            case 'L': l = min(l + 1, W); break;
            case 'R': r = max(r - 1, 1); break;
            case 'U': u = min(u + 1, H); break;
            case 'D': d = max(d - 1, 1); break;
        }
    }

    if (l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    return 0;
}
