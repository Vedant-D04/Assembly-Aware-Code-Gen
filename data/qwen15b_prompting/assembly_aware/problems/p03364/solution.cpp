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
                if (board[i][i] != board[N + i][N - i]) {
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
