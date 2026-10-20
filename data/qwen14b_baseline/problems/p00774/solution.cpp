#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    while (true) {
        int H;
        cin >> H;
        if (H == 0) break;
        
        vector<vector<int>> board(H, vector<int>(5));
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < 5; ++j) {
                cin >> board[i][j];
            }
        }
        
        int score = 0;
        bool hasDisappeared;
        
        do {
            hasDisappeared = false;
            
            // Step 1: Find and mark stones to disappear
            vector<vector<bool>> toDisappear(H, vector<bool>(5, false));
            for (int i = 0; i < H; ++i) {
                for (int j = 0; j <= 2; ++j) {
                    if (board[i][j] != 0 && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2]) {
                        toDisappear[i][j] = toDisappear[i][j+1] = toDisappear[i][j+2] = true;
                        hasDisappeared = true;
                    }
                }
            }
            
            // Step 2: Calculate score and clear marked stones
            for (int i = 0; i < H; ++i) {
                for (int j = 0; j < 5; ++j) {
                    if (toDisappear[i][j]) {
                        score += board[i][j];
                        board[i][j] = 0;
                    }
                }
            }
            
            // Step 3: Drop stones
            for (int j = 0; j < 5; ++j) {
                vector<int> column;
                for (int i = H - 1; i >= 0; --i) {
                    if (board[i][j] != 0) {
                        column.push_back(board[i][j]);
                    }
                }
                reverse(column.begin(), column.end());
                for (int i = 0; i < H; ++i) {
                    if (i < column.size()) {
                        board[i][j] = column[i];
                    } else {
                        board[i][j] = 0;
                    }
                }
            }
        } while (hasDisappeared);
        
        cout << score << endl;
    }
    
    return 0;
}
