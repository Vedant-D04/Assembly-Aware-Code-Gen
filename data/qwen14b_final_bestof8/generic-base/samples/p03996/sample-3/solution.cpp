#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;

    vector<int> counts(M + 1, 0);
    for (int i = 0; i < Q; ++i) {
        int ai;
        cin >> ai;
        counts[ai]++;
    }

    bool possible = true;
    for (int i = 1; i <= M; ++i) {
        if (counts[i] % N != 0) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << endl;

    return 0;
}
