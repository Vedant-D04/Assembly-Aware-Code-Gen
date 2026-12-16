#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        pos[i] = i - 1;
    }

    vector<int> seq(n);
    for (int i = 0; i < n; ++i) {
        seq[i] = i + 1;
    }

    for (int i = 0; i < m; ++i) {
        int e;
        cin >> e;
        int p = pos[e];
        if (p > 0) {
            swap(seq[p], seq[p - 1]);
            swap(pos[seq[p]], pos[seq[p - 1]]);
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << seq[i] << '\n';
    }

    return 0;
}
