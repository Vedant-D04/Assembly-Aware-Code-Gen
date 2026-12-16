#include <iostream>
#include <string>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert starting position to 0-based index
    --sr;
    --sc;

    for (long long i = 0; i < N; ++i) {
        // Calculate possible positions after Takahashi's move
        long long t_r = sr, t_c = sc;
        if (S[i] == 'L') --t_c;
        else if (S[i] == 'R') ++t_c;
        else if (S[i] == 'U') --t_r;
        else if (S[i] == 'D') ++t_r;

        // Check if Takahashi can remove the piece
        if (t_r < 0 || t_r >= H || t_c < 0 || t_c >= W) {
            cout << "NO";
            return 0;
        }

        // Calculate possible positions after Aoki's move
        long long a_r = t_r, a_c = t_c;
        if (T[i] == 'L') --a_c;
        else if (T[i] == 'R') ++a_c;
        else if (T[i] == 'U') --a_r;
        else if (T[i] == 'D') ++a_r;

        // Check if Aoki removes the piece
        if (a_r < 0 || a_r >= H || a_c < 0 || a_c >= W) {
            cout << "NO";
            return 0;
        }

        // Update current position
        sr = a_r;
        sc = a_c;
    }

    cout << "YES";
    return 0;
}
