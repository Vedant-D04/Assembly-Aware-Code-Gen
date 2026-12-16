#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;

        vector<int> blood(K);
        for (int i = 0; i < K; ++i) {
            cin >> blood[i];
        }

        vector<vector<int>> vampires(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> vampires[i][j];
            }
        }

        bool possible = true;
        for (const auto& vampire : vampires) {
            vector<int> needed(K);
            for (int j = 0; j < K; ++j) {
                needed[j] = vampire[j];
            }

            for (int i = 0; i < K && possible; ++i) {
                int max_units = min(blood[i] / needed[i], K);
                for (int j = 0; j < K; ++j) {
                    blood[j] -= max_units * needed[j];
                }
            }

            for (int i = 0; i < K; ++i) {
                if (needed[i] > 0 && blood[i] < needed[i]) {
                    possible = false;
                    break;
                }
            }
        }

        cout << (possible ? "Yes\n" : "No\n");
    }

    return 0;
}
