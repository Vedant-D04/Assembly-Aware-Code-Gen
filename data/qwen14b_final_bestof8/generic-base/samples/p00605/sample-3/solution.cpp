#include <iostream>
#include <vector>
#include <array>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> totalNeeded(K, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            totalNeeded[j] += B[i][j];
        }
    }
    for (int i = 0; i < K; ++i) {
        if (totalNeeded[i] > S[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    int N, K;
    while (cin >> N >> K && (N != 0 || K != 0)) {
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
        cout << (canPrepareDinner(N, K, S, B) ? "Yes" : "No") << endl;
    }
    return 0;
}
