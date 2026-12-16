#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m);
    unordered_set<int> used;
    vector<bool> processed(n + 1, false);

    for (int i = 0; i < m; ++i) {
        cin >> e[i];
        used.insert(e[i]);
    }

    for (int i = m - 1; i >= 0; --i) {
        if (!processed[e[i]]) {
            cout << e[i] << '\n';
            processed[e[i]] = true;
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (!processed[i]) {
            cout << i << '\n';
        }
    }

    return 0;
}
