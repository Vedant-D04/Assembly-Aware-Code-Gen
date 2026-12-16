#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<string> board(N);
    for (int i = 0; i < N; ++i) {
        cin >> board[i];
    }

    int count = 0;
    for (int A = 0; A < N; ++A) {
        for (int B = 0; B < N; ++B) {
            bool good = true;
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    int new_i = (i + A) % N;
                    int new_j = (j + B) % N;
                    if (board[new_i][new_j] != board[new_j][new_i]) {
                        good = false;
                        break;
                    }
                }
                if (!good) break;
            }
            if (good) {
                ++count;
            }
        }
    }

    cout << count << endl;
    return 0;
}
