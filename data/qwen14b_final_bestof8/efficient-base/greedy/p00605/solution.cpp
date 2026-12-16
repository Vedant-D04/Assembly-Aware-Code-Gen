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
        for (int i = 0; i < N; ++i) {
            vector<int> needed(K);
            for (int j = 0; j < K; ++j) {
                needed[j] = B[i][j];
            }

            sort(needed.begin(), needed.end());
            sort(S.begin(), S.end());

            for (int j = 0; j < K; ++j) {
                if (needed[j] > S[j]) {
                    possible = false;
                    break;
                }
            }

            if (!possible) break;
        }

        cout << (possible ? "Yes\n" : "No\n");
    }

    return 0;
}
