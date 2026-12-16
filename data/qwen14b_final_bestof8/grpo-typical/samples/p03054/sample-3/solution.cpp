#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sx, sy;
    cin >> sx >> sy;
    string S, T;
    cin >> S >> T;

    int l = 1, r = W, u = 1, d = H;
    for (int i = N - 1; i >= 0; --i) {
        char t_move = T[i];
        char s_move = S[i];

        if (t_move == 'L') r = min(r + 1, W);
        if (t_move == 'R') l = max(l - 1, 1);
        if (t_move == 'U') d = min(d + 1, H);
        if (t_move == 'D') u = max(u - 1, 1);

        if (s_move == 'L') l = min(l + 1, W);
        if (s_move == 'R') r = max(r - 1, 1);
        if (s_move == 'U') u = min(u + 1, H);
        if (s_move == 'D') d = max(d - 1, 1);
    }

    if (l < sy && sy < r && u < sx && sx < d) cout << "YES" << '\n';
    else cout << "NO" << '\n';

    return 0;
}
