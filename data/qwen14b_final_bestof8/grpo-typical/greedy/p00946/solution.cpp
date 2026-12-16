#include <iostream>
#include <vector>

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

using namespace std;

typedef long long int lli;

int main () {
    int n, m;
    cin >> n >> m;
    vector<int> e(m, 0);
    REP (i, 0, m) cin >> e[i];
    vector<bool> used(n + 1, false);
    vector<int> result;

    // Process the requests
    for (int i = m - 1; i >= 0; i--) {
        if (!used[e[i]]) {
            used[e[i]] = true;
            result.push_back(e[i]);
        }
    }

    // Add remaining unused elements
    for (int i = n; i >= 1; i--) {
        if (!used[i]) {
            result.push_back(i);
        }
    }

    // Print the result
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        cout << *it << '\n';
    }

    return 0;
}
