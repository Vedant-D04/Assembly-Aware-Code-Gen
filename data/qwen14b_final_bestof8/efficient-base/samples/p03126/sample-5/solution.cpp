#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<bool> liked(M + 1, true);

    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        vector<bool> current(M + 1, false);
        for (int j = 0; j < K; ++j) {
            int food;
            cin >> food;
            current[food] = true;
        }
        for (int j = 1; j <= M; ++j) {
            liked[j] &= current[j];
        }
    }

    int result = 0;
    for (int i = 1; i <= M; ++i) {
        if (liked[i]) {
            ++result;
        }
    }

    cout << result << '\n';

    return 0;
}
