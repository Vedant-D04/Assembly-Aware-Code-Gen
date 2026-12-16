#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

bool canPrepareDinner(int N, int K, const vector<int>& S, const vector<vector<int>>& B) {
    vector<int> total(K, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < K; ++j) {
            total[j] += B[i][j];
        }
    }

    for (int i = 0; i < K; ++i) {
        if (total[i] > S[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    while (true) {
        scanf("%d %d", &N, &K);
        if (N == 0 && K == 0) break;

        vector<int> S(K);
        for (int i = 0; i < K; ++i) {
            scanf("%d", &S[i]);
        }

        vector<vector<int>> B(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                scanf("%d", &B[i][j]);
            }
        }

        printf("%s\n", canPrepareDinner(N, K, S, B) ? "Yes" : "No");
    }

    return 0;
}
