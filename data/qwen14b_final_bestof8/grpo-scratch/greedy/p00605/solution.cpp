#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> available(K, 0);
    for (int i = 0; i < N; ++i) {
        vector<int> needed(K, 0);
        for (int j = 0; j < K; ++j) {
            needed[j] = B[i][j];
        }
        // Try to satisfy the current vampire's needs
        bool satisfied = true;
        for (int j = 0; j < K; ++j) {
            if (available[j] < needed[j]) {
                satisfied = false;
                break;
            }
        }
        if (!satisfied) {
            return false;
        }
        // Subtract the used blood from the available blood
        for (int j = 0; j < K; ++j) {
            available[j] -= needed[j];
        }
    }
    return true;
}

int main() {
    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) {
            break;
        }
        vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            cin >> S[i];
        }
        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> B[i][j];
            }
        }
        if (canPrepareDinner(N, K, S, B)) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
