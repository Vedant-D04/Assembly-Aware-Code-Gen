#include <iostream>
#include <string>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    long long s_r, s_c;
    cin >> s_r >> s_c;
    string S, T;
    cin >> S >> T;

    bool can_remove = false;

    for (long long i = 0; i < N; ++i) {
        // Check if Takahashi can remove the piece in this step
        if ((S[i] == 'L' && s_c == 1) || (S[i] == 'R' && s_c == W) || 
            (S[i] == 'U' && s_r == 1) || (S[i] == 'D' && s_r == H)) {
            can_remove = true;
            break;
        }

        // Move the piece according to Takahashi's move
        if (S[i] == 'L') s_c--;
        else if (S[i] == 'R') s_c++;
        else if (S[i] == 'U') s_r--;
        else if (S[i] == 'D') s_r++;

        // Check if the piece is out of bounds after Takahashi's move
        if (s_c < 1 || s_c > W || s_r < 1 || s_r > H) {
            can_remove = true;
            break;
        }

        // Check if Aoki can remove the piece in this step
        if ((T[i] == 'L' && s_c == 1) || (T[i] == 'R' && s_c == W) || 
            (T[i] == 'U' && s_r == 1) || (T[i] == 'D' && s_r == H)) {
            can_remove = false;
            break;
        }

        // Move the piece according to Aoki's move
        if (T[i] == 'L') s_c--;
        else if (T[i] == 'R') s_c++;
        else if (T[i] == 'U') s_r--;
        else if (T[i] == 'D') s_r++;

        // Check if the piece is out of bounds after Aoki's move
        if (s_c < 1 || s_c > W || s_r < 1 || s_r > H) {
            can_remove = false;
            break;
        }
    }

    if (can_remove) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
