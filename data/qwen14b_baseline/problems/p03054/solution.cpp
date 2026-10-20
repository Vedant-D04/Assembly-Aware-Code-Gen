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

    // Directions: L, R, U, D
    int dr[] = {0, 0, -1, 1};
    int dc[] = {-1, 1, 0, 0};

    // Check if the piece can be removed by Takahashi
    bool canRemove = false;
    for (long long i = 0; i < N; ++i) {
        // Takahashi's move
        int s_dir = S[i] == 'L' ? 0 : S[i] == 'R' ? 1 : S[i] == 'U' ? 2 : 3;
        long long nr = s_r + dr[s_dir];
        long long nc = s_c + dc[s_dir];
        if (nr < 1 || nr > H || nc < 1 || nc > W) {
            canRemove = true;
            break;
        }

        // Aoki's optimal move
        bool aokiCanMove = false;
        for (int a_dir = 0; a_dir < 4; ++a_dir) {
            long long anr = nr + dr[a_dir];
            long long anc = nc + dc[a_dir];
            if (anr < 1 || anr > H || anc < 1 || anc > W) {
                aokiCanMove = true;
                break;
            }
        }
        if (!aokiCanMove) {
            canRemove = true;
            break;
        }
    }

    if (canRemove) {
        cout << "NO" << endl;
    } else {
        cout << "YES" << endl;
    }

    return 0;
}
