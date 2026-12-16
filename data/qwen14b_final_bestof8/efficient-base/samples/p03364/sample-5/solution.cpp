#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<vector<char>> board(N, vector<char>(N));

    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < N; ++j) {
            board[i][j] = s[j];
        }
    }

    int count = 0;
    for (int A = 0; A < N; ++A) {
        for (int B = 0; B < N; ++B) {
            bool good = true;
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    if (board[(i + A) % N][(j + B) % N] != board[(j + B) % N][(i + A) % N]) {
                        good = false;
                        break;
                    }
                }
                if (!good) break;
            }
            if (good) ++count;
        }
    }

    cout << count << '\n';
    return 0;
}
