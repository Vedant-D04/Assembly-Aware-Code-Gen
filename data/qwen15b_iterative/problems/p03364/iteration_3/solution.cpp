#include <iostream>
#include <vector>
#include <unordered_map>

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
    
    unordered_map<char, char> letterMap;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            letterMap[board[i][j]] = board[N + i][N + j];
        }
    }
    
    int count = 0;
    for (char key : letterMap) {
        if (key == letterMap[key]) {
            count++;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
