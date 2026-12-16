#include <iostream>
#include <string>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Directions for L, R, U, D
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    // Function to get the index of the direction character
    auto get_direction_index = [](char c) -> int {
        switch (c) {
            case 'L': return 0;
            case 'R': return 1;
            case 'U': return 2;
            case 'D': return 3;
        }
        return -1;
    };

    for (int i = 0; i < N; ++i) {
        int s_dir = get_direction_index(S[i]);
        int t_dir = get_direction_index(T[i]);

        // Takahashi's move
        int new_sr = sr + dx[s_dir];
        int new_sc = sc + dy[s_dir];

        // Check if Takahashi can remove the piece
        if (new_sr <= 0 || new_sr > H || new_sc <= 0 || new_sc > W) {
            cout << "NO" << endl;
            return 0;
        }

        // Aoki's move
        sr = new_sr + dx[t_dir];
        sc = new_sc + dy[t_dir];

        // Check if Aoki can keep the piece on the grid
        if (sr <= 0 || sr > H || sc <= 0 || sc > W) {
            cout << "NO" << endl;
            return 0;
        }
    }

    cout << "YES" << endl;
    return 0;
}
