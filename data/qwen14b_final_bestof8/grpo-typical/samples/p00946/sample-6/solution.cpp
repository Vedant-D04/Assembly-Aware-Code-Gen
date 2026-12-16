#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m);
    for (int i = 0; i < m; ++i) cin >> e[i];
    
    vector<bool> moved(n + 1, false);
    for (int i = m - 1; i >= 0; --i) {
        int val = e[i];
        if (!moved[val]) {
            moved[val] = true;
            cout << val << '\n';
        }
    }
    
    for (int i = 1; i <= n; ++i) {
        if (!moved[i]) {
            cout << i << '\n';
        }
    }
    
    return 0;
}
