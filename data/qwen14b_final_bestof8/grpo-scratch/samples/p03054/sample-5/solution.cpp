#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int H, W, N;
    cin >> H >> W >> N;
    
    int sr, sc;
    cin >> sr >> sc;
    
    string S, T;
    cin >> S >> T;
    
    // Initialize positions
    int r = sr, c = sc;
    
    // Directions: L, R, U, D
    vector<pair<int, int>> directions = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    
    // Function to check if a position is within the grid
    auto isValid = [&](int x, int y) {
        return x >= 1 && x <= H && y >= 1 && y <= W;
    };
    
    for (int i = 0; i < N; ++i) {
        // Takahashi's turn
        char s_move = S[i];
        int dir_index = (s_move == 'L') ? 0 : (s_move == 'R') ? 1 : (s_move == 'U') ? 2 : 3;
        int new_r = r + directions[dir_index].first;
        int new_c = c + directions[dir_index].second;
        
        if (isValid(new_r, new_c)) {
            r = new_r;
            c = new_c;
        }
        
        // Aoki's turn
        char t_move = T[i];
        dir_index = (t_move == 'L') ? 0 : (t_move == 'R') ? 1 : (t_move == 'U') ? 2 : 3;
        new_r = r + directions[dir_index].first;
        new_c = c + directions[dir_index].second;
        
        if (isValid(new_r, new_c)) {
            r = new_r;
            c = new_c;
        }
    }
    
    // Check if the piece is still on the grid
    if (isValid(r, c)) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    
    return 0;
}
