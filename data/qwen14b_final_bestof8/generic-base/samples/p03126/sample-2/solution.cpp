#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> likes(N);
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        likes[i].resize(K);
        for (int j = 0; j < K; ++j) {
            cin >> likes[i][j];
        }
    }

    vector<int> food(M + 1, N);
    for (int i = 0; i < N; ++i) {
        for (int f : likes[i]) {
            --food[f];
        }
    }

    int count = 0;
    for (int i = 1; i <= M; ++i) {
        if (food[i] == 0) {
            ++count;
        }
    }

    cout << count << '\n';
    return 0;
}
