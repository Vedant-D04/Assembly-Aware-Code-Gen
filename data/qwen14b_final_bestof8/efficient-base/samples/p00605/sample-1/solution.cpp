#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N, K;
        cin >> N >> K;
        if (N == 0 && K == 0) break;

        vector<int> S(K);
        for (int i = 0; i < K; ++i) cin >> S[i];

        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) cin >> B[i][j];
        }

        bool possible = true;
        for (int i = 0; i < K; ++i) {
            int total_needed = 0;
            for (int j = 0; j < N; ++j) {
                total_needed += B[j][i];
            }
            if (total_needed > S[i]) {
                possible = false;
                break;
            }
        }

        cout << (possible ? "Yes" : "No") << '\n';
    }

    return 0;
}
