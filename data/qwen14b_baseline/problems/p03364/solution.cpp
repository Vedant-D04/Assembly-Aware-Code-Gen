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
            bool isGood = true;
            for (int i = 0; i < N; ++i) {
                for (int j = 0; j < N; ++j) {
                    char original = board[(i + A) % N][(j + B) % N];
                    char mirrored = board[(j + A) % N][(i + B) % N];
                    if (original != mirrored) {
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
