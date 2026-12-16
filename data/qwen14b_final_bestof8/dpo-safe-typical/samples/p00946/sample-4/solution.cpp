#include <iostream>
#include <vector>

using namespace std;

#define REP(i, a, b) for (int i = int(a); i < int(b); i++)

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m);
    vector<bool> used(n + 1, false);
    REP(i, 0, m) {
        cin >> e[i];
        used[e[i]] = true;
    }

    // Print the requested elements in reverse order
    for (int i = m - 1; i >= 0; i--) {
        cout << e[i] << '\n';
    }

    // Print the remaining elements
    REP(i, 1, n + 1) {
        if (!used[i]) {
            cout << i << '\n';
        }
    }

    return 0;
}
