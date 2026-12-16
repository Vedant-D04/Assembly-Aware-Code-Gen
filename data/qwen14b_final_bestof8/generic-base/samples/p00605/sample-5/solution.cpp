#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> required(K, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            required[j] += B[i][j];
        }
    }
    return inner_product(required.begin(), required.end(), S.begin(), true, logical_and<>(), less_equal<>());
}

int main() {
    int N, K;
    while (true) {
        cin >> N >> K;
        if (N == 0 && K == 0) break;
        vector<int> S(K);
        for (int& s : S) cin >> s;
        vector<vector<int>> B(N, vector<int>(K));
        for (auto& row : B) for (int& b : row) cin >> b;
        cout << (canPrepareDinner(N, K, S, B) ? "Yes" : "No") << "\n";
    }
    return 0;
}
