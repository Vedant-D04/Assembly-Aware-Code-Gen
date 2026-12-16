#include <iostream>
#include <string>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int s_r, s_c;
    cin >> s_r >> s_c;
    string S, T;
    cin >> S >> T;

    // Directions for L, R, U, D
    int dr[] = {0, 0, -1, 1};
    int dc[] = {-1, 1, 0, 0};

    // Function to get the index of direction character
    auto get_dir_index = [](char c) -> int {
        switch(c) {
            case 'L': return 0;
            case 'R': return 1;
            case 'U': return 2;
            case 'D': return 3;
            default: return -1;
        }
    };

    // Simulate the game
    bool takahashi_turn = true;
    for(int i = 0; i < N; ++i) {
        int tr = s_r, tc = s_c;
        if(takahashi_turn) {
            int dir = get_dir_index(S[i]);
            tr += dr[dir];
            tc += dc[dir];
        } else {
            int dir = get_dir_index(T[i]);
            tr += dr[dir];
            tc += dc[dir];
        }

        // Check if the piece is out of bounds
        if(tr < 1 || tr > H || tc < 1 || tc > W) {
            cout << "NO" << endl;
            return 0;
        }

        // Move the piece
        s_r = tr;
        s_c = tc;

        // Switch turns
        takahashi_turn = !takahashi_turn;
    }

    // If we reach here, the piece is still on the grid
    cout << "YES" << endl;
    return 0;
}
