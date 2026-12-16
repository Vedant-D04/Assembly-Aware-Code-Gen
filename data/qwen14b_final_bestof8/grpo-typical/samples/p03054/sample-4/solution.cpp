#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;

    int l = 0, r = W + 1, u = 0, d = H + 1;

    for (int i = N - 1; i >= 0; i -= 2) {
        if (i == N - 1) {
            if (T[i] == 'L' && r != 1) r = min(r + 1, W + 1);
            if (T[i] == 'R' && l != W) l = max(l - 1, 0);
            if (T[i] == 'U' && d != 1) d = min(d + 1, H + 1);
            if (T[i] == 'D' && u != H) u = max(u - 1, 0);
            if (S[i] == 'L') l = min(l + 1, W);
            if (S[i] == 'R') r = max(r - 1, 1);
            if (S[i] == 'U') u = min(u + 1, H);
            if (S[i] == 'D') d = max(d - 1, 1);
        }

        if (i == 0 || i - 1 >= 0) {
            if (T[i - 1] == 'L' && r != 1) r = min(r + 1, W + 1);
            if (T[i - 1] == 'R' && l != W) l = max(l - 1, 0);
            if (T[i - 1] == 'U' && d != 1) d = min(d + 1, H + 1);
            if (T[i - 1] == 'D' && u != H) u = max(u - 1, 0);
            if (S[i - 1] == 'L') l = min(l + 1, W);
            if (S[i - 1] == 'R') r = max(r - 1, 1);
            if (S[i - 1] == 'U') u = min(u + 1, H);
            if (S[i - 1] == 'D') d = max(d - 1, 1);
        }
    }

    if (l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    return 0;
}
