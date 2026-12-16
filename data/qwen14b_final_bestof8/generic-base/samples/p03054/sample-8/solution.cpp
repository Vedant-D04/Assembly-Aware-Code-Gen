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
        // Determine the potential moves for Takahashi and Aoki
        int tr = sr, tc = sc;
        if (S[i] == 'L') --tc;
        else if (S[i] == 'R') ++tc;
        else if (S[i] == 'U') --tr;
        else if (S[i] == 'D') ++tr;

        if (tr >= 1 && tr <= H && tc >= 1 && tc <= W) {
            sr = tr;
            sc = tc;
        }

        tr = sr, tc = sc;
        if (T[i] == 'L') --tc;
        else if (T[i] == 'R') ++tc;
        else if (T[i] == 'U') --tr;
        else if (T[i] == 'D') ++tr;

        if (tr >= 1 && tr <= H && tc >= 1 && tc <= W) {
            sr = tr;
            sc = tc;
        } else {
            cout << "NO" << endl;
            return 0;
        }
    }

    cout << "YES" << endl;
    return 0;
}
