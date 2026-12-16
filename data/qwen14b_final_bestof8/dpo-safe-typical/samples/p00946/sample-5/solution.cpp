#include <iostream>
#include <vector>

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

using namespace std;

typedef long long int lli;

int main () {
    int n, m;
    cin >> n >> m;
    vector<int> e(m, 0);
    REP(i, 0, m) cin >> e[i];
    bool used[n + 1];
    memset(used, 0, sizeof(used));
    for (int i = e.size() - 1; i >= 0; i--) {
        if (!used[e[i]]) {
            used[e[i]] = true;
            cout << e[i] << '\n';
        }
    }
    REP(i, 1, n + 1) {
        if (!used[i]) {
            cout << i << '\n';
        }
    }
    return 0;
}
