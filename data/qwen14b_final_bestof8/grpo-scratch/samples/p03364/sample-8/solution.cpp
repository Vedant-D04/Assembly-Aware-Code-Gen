#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<vector<char>> board(N, vector<char>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> board[i][j];
        }
    }

    int count = 0;
    for (int A = 0; A < N; ++A) {
        for (int B = 0; B < N; ++B) {
            bool isGood = true;
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    if (board[(i + A) % N][(j + B) % N] != board[(j + A) % N][(i + B) % N]) {
                        isGood = false;
                        break;
                    }
                }
                if (!isGood) break;
            }
            if (isGood) {
                ++count;
            }
        }
    }

    cout << count << endl;
    return 0;
}
