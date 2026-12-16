#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<string> board(N);
    for (auto &row : board) cin >> row;

    int count = 0;
    for (int A = 0; A < N; ++A) {
        for (int B = 0; B < N; ++B) {
            bool good = true;
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    if (board[(i + A) % N][(j + B) % N] != board[(j + A) % N][(i + B) % N]) {
                        good = false;
                        break;
                    }
                }
                if (!good) break;
            }
            if (good) ++count;
        }
    }
    cout << count << endl;
    return 0;
}
