#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;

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

        bool possible = true;
        for (int mask = 1; mask < (1 << N); ++mask) {
            vector<int> used(K, 0);
            int count = __builtin_popcount(mask);

            for (int i = 0; i < N; ++i) {
                if (mask & (1 << i)) {
                    for (int j = 0; j < K; ++j) {
                        used[j] += B[i][j];
                    }
                }
            }

            if (count > K) continue;

            bool valid = true;
            for (int j = 0; j < K; ++j) {
                if (used[j] > S[j]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                possible = false;
                break;
            }
        }

        cout << (possible ? "Yes" : "No") << "\n";
    }

    return 0;
}
