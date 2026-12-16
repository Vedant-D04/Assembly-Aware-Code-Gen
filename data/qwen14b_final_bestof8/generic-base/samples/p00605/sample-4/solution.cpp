#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    while (cin >> N >> K && (N || K)) {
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

        vector<int> required(K, 0);
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                required[j] += B[i][j];
            }
        }

        bool possible = true;
        for (int i = 0; i < K; ++i) {
            if (S[i] < required[i]) {
                possible = false;
                break;
            }
        }

        cout << (possible ? "Yes\n" : "No\n");
    }

    return 0;
}
