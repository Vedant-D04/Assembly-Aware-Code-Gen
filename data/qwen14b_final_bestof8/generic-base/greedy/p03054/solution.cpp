#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert directions to delta coordinates
    vector<pair<int, int>> dir = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    map<char, pair<int, int>> move_map = {{'L', dir[0]}, {'R', dir[1]}, {'U', dir[2]}, {'D', dir[3]}};

    // Initialize boundaries
    int min_r = 1, max_r = H, min_c = 1, max_c = W;

    for (int i = 0; i < N; ++i) {
        char s_move = S[i];
        char t_move = T[i];

        // Calculate potential new positions
        int new_sr = sr + move_map[s_move].first;
        int new_sc = sc + move_map[s_move].second;
        int new_tr = sr + move_map[t_move].first;
        int new_tc = sc + move_map[t_move].second;

        // Check if Takahashi can remove the piece
        if ((new_sr < min_r || new_sr > max_r || new_sc < min_c || new_sc > max_c) &&
            (new_tr < min_r || new_tr > max_r || new_tc < min_c || new_tc > max_c)) {
            cout << "NO";
            return 0;
        }

        // Update boundaries based on Aoki's optimal move
        if (new_tr >= min_r && new_tr <= max_r && new_tc >= min_c && new_tc <= max_c) {
            sr = new_tr;
            sc = new_tc;
        } else {
            // Aoki cannot move the piece out of bounds, so it stays
            // Update boundaries to exclude the current position
            if (sr == min_r) ++min_r;
            if (sr == max_r) --max_r;
            if (sc == min_c) ++min_c;
            if (sc == max_c) --max_c;
        }
    }

    // If we reach here, the piece is still on the grid
    cout << "YES";
    return 0;
}
