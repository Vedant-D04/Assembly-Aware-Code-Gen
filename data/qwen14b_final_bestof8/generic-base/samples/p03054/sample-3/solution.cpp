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
        bool canRemove = false;

        // Check if Takahashi can remove the piece
        if ((S[i] == 'L' && sc > 1) || (S[i] == 'R' && sc < W) || 
            (S[i] == 'U' && sr > 1) || (S[i] == 'D' && sr < H)) {
            canRemove = true;
        }

        // Check if Aoki can counter Takahashi's move
        if ((T[i] == 'L' && sc > 1 && S[i] != 'R') || 
            (T[i] == 'R' && sc < W && S[i] != 'L') || 
            (T[i] == 'U' && sr > 1 && S[i] != 'D') || 
            (T[i] == 'D' && sr < H && S[i] != 'U')) {
            canRemove = false;
        }

        if (canRemove) {
            cout << "YES";
            return 0;
        }

        // Update position based on Aoki's optimal move
        if (T[i] == 'L' && sc > 1) --sc;
        else if (T[i] == 'R' && sc < W) ++sc;
        else if (T[i] == 'U' && sr > 1) --sr;
        else if (T[i] == 'D' && sr < H) ++sr;
    }

    cout << "NO";
    return 0;
}
