#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

typedef long long int lli;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m);
    unordered_set<int> used;

    for (int i = 0; i < m; ++i) {
        cin >> e[i];
        used.insert(e[i]);
    }

    for (auto it = e.rbegin(); it != e.rend(); ++it) {
        cout << *it << '\n';
    }

    for (int i = n; i > 0; --i) {
        if (used.find(i) == used.end()) {
            cout << i << '\n';
        }
    }

    return 0;
}
