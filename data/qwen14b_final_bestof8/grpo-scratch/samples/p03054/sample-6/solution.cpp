#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Initialize the boundaries
    long long top = 1, bottom = H, left = 1, right = W;

    for (long long i = 0; i < N; ++i) {
        char ts = S[i];
        char ta = T[i];

        // Determine the next positions if both move
        long long ntr = sr, ntc = sc;
        if (ts == 'U') ntr--;
        else if (ts == 'D') ntr++;
        else if (ts == 'L') ntc--;
        else if (ts == 'R') ntc++;

        long long nar = sr, nac = sc;
        if (ta == 'U') nar--;
        else if (ta == 'D') nar++;
        else if (ta == 'L') nac--;
        else if (ta == 'R') nac++;

        // Determine the next positions if Takahashi moves and Aoki does not
        long long ntr2 = sr, ntc2 = sc;
        if (ts == 'U') ntr2--;
        else if (ts == 'D') ntr2++;
        else if (ts == 'L') ntc2--;
        else if (ts == 'R') ntc2++;

        // Determine the next positions if Aoki moves and Takahashi does not
        long long nar2 = sr, nac2 = sc;
        if (ta == 'U') nar2--;
        else if (ta == 'D') nar2++;
        else if (ta == 'L') nac2--;
        else if (ta == 'R') nac2++;

        // Update boundaries based on optimal moves
        if (ntr >= top && ntr <= bottom && ntc >= left && ntc <= right) {
            if (nar2 < top || nar2 > bottom || nac2 < left || nac2 > right) {
                cout << "YES" << endl;
                return 0;
            }
        }

        if (nar >= top && nar <= bottom && nac >= left && nac <= right) {
            if (ntr2 < top || ntr2 > bottom || ntc2 < left || ntc2 > right) {
                cout << "YES" << endl;
                return 0;
            }
        }

        // If both moves lead to a valid position, update boundaries
        if (ntr >= top && ntr <= bottom && ntc >= left && ntc <= right) {
            top = max(top, ntr);
            bottom = min(bottom, ntr);
            left = max(left, ntc);
            right = min(right, ntc);
        }

        if (nar >= top && nar <= bottom && nac >= left && nac <= right) {
            top = max(top, nar);
            bottom = min(bottom, nar);
            left = max(left, nac);
            right = min(right, nac);
        }

        // If the piece is out of bounds, end the game
        if (sr < top || sr > bottom || sc < left || sc > right) {
            cout << "NO" << endl;
            return 0;
        }

        // Update the current position based on optimal moves
        if (ntr >= top && ntr <= bottom && ntc >= left && ntc <= right) {
            if (nar2 < top || nar2 > bottom || nac2 < left || nac2 > right) {
                sr = ntr;
                sc = ntc;
            } else {
                sr = nar;
                sc = nac;
            }
        } else {
            sr = nar;
            sc = nac;
        }
    }

    // If the loop completes without removing the piece, it remains on the grid
    cout << "YES" << endl;
    return 0;
}
