#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<vector<char>> board(N, vector<char>(N));
    for (int i = 0; i < N; ++i) {
        string line;
        cin >> line;
        for (int j = 0; j < N; ++j) {
            board[i][j] = line[j];
        }
    }
    
    int count = 0;
    for (int A = 0; A < N; ++A) {
        for (int B = 0; B < N; ++B) {
            bool good = true;
            for (int i = 0; i < N; ++i) {
                if (board[i][i] != board[i + A][i + B]) {
                    good = false;
                    break;
                }
            }
            if (good) {
                count++;
            }
        }
    }
    
    cout << count << endl;
    
    return 0;
}
