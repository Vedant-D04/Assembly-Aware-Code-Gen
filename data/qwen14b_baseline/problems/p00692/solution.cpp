#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>

using namespace std;

struct State {
    vector<int> board;
    int penalty;

    bool operator<(const State& other) const {
        return penalty > other.penalty;
    }
};

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool isValid(int x, int y) {
    return x >= 0 && x < 5 && y >= 0 && y < 4;
}

int getIdx(int x, int y) {
    return x * 4 + y;
}

int main() {
    int N;
    cin >> N;

    while (N--) {
        vector<int> board(20);
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 4; ++j) {
                cin >> board[getIdx(i, j)];
            }
        }

        priority_queue<State> pq;
        unordered_set<string> visited;

        auto encode = [](const vector<int>& board) {
            string s;
            for (int num : board) {
                s += char(num + '0');
            }
            return s;
        };

        auto decode = [](const string& s) {
            vector<int> board(20);
            for (int i = 0; i < 20; ++i) {
                board[i] = s[i] - '0';
            }
            return board;
        };

        pq.push({board, 20});
        visited.insert(encode(board));

        while (!pq.empty()) {
            State current = pq.top();
            pq.pop();

            if (current.penalty == 0) {
                cout << 0 << endl;
                break;
            }

            for (int i = 0; i < 5; ++i) {
                for (int j = 0; j < 4; ++j) {
                    if (current.board[getIdx(i, j)] == 0) continue;
                    for (int k = 0; k < 4; ++k) {
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        if (isValid(ni, nj) && current.board[getIdx(ni, nj)] == current.board[getIdx(i, j)]) {
                            vector<int> newBoard = current.board;
                            newBoard[getIdx(i, j)] = 0;
                            newBoard[getIdx(ni, nj)] = 0;

                            // Compact the board
                            vector<int> compactBoard;
                            for (int num : newBoard) {
                                if (num != 0) {
                                    compactBoard.push_back(num);
                                }
                            }
                            newBoard = compactBoard;

                            string newState = encode(newBoard);
                            if (visited.find(newState) == visited.end()) {
                                visited.insert(newState);
                                pq.push({newBoard, current.penalty - 2});
                            }
                        }
                    }
                }
            }
        }

        if (pq.empty()) {
            cout << 20 << endl;
        }
    }

    return 0;
}
