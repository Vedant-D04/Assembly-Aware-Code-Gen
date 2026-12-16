#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long H, W, N;
    cin >> H >> W >> N;

    long long s_r, s_c;
    cin >> s_r >> s_c;

    string S, T;
    cin >> S >> T;

    // Directions: L, R, U, D
    const int dx[] = {0, 0, -1, 1};
    const int dy[] = {-1, 1, 0, 0};

    auto out_of_bounds = [&](long long r, long long c) {
        return r < 1 || r > H || c < 1 || c > W;
    };

    for (long long i = 0; i < N; ++i) {
        char s_move = S[i];
        char t_move = T[i];

        int s_dir = s_move == 'L' ? 0 : s_move == 'R' ? 1 : s_move == 'U' ? 2 : 3;
        int t_dir = t_move == 'L' ? 0 : t_move == 'R' ? 1 : t_move == 'U' ? 2 : 3;

        // Takahashi's turn
        long long new_r = s_r + dx[s_dir];
        long long new_c = s_c + dy[s_dir];
        if (!out_of_bounds(new_r, new_c)) {
            s_r = new_r;
            s_c = new_c;
        }

        // Aoki's turn
        new_r = s_r + dx[t_dir];
        new_c = s_c + dy[t_dir];
        if (!out_of_bounds(new_r, new_c)) {
            s_r = new_r;
            s_c = new_c;
        } else {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}
