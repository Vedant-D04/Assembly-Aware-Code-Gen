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

    // Check if the initial position is out of bounds
    if (sr < 1 || sr > H || sc < 1 || sc > W) {
        cout << "NO" << endl;
        return 0;
    }

    for (int i = 0; i < N; ++i) {
        // Determine Takahashi's move
        char s_move = S[i];
        int tr = sr, tc = sc;
        switch (s_move) {
            case 'L':
                tc--;
                break;
            case 'R':
                tc++;
                break;
            case 'U':
                tr--;
                break;
            case 'D':
                tr++;
                break;
        }

        // Determine Aoki's move
        char t_move = T[i];
        switch (t_move) {
            case 'L':
                tc--;
                break;
            case 'R':
                tc++;
                break;
            case 'U':
                tr--;
                break;
            case 'D':
                tr++;
                break;
        }

        // Check if the piece is out of bounds after both moves
        if (tr < 1 || tr > H || tc < 1 || tc > W) {
            cout << "NO" << endl;
            return 0;
        }

        // Update the piece's position
        sr = tr;
        sc = tc;
    }

    // If the loop completes without removing the piece, it remains on the grid
    cout << "YES" << endl;
    return 0;
}
