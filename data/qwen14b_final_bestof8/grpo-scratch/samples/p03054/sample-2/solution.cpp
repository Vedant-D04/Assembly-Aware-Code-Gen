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
    
    for (int i = 0; i < N; ++i) {
        // Takahashi's turn: Try to move the piece
        if (S[i] == 'L' && sc > 1) {
            sc--;
        } else if (S[i] == 'R' && sc < W) {
            sc++;
        } else if (S[i] == 'U' && sr > 1) {
            sr--;
        } else if (S[i] == 'D' && sr < H) {
            sr++;
        }
        
        // Check if the piece is out of bounds
        if (sr < 1 || sr > H || sc < 1 || sc > W) {
            cout << "NO" << endl;
            return 0;
        }
        
        // Aoki's turn: Try to move the piece back
        if (T[i] == 'L' && sc > 1) {
            sc--;
        } else if (T[i] == 'R' && sc < W) {
            sc++;
        } else if (T[i] == 'U' && sr > 1) {
            sr--;
        } else if (T[i] == 'D' && sr < H) {
            sr++;
        }
        
        // Check if the piece is out of bounds
        if (sr < 1 || sr > H || sc < 1 || sc > W) {
            cout << "NO" << endl;
            return 0;
        }
    }
    
    // If the piece remains on the grid after N steps
    cout << "YES" << endl;
    
    return 0;
}
