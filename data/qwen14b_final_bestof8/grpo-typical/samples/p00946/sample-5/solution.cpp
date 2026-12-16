#include <iostream>
#include <vector>

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m);
    REP(i, 0, m) cin >> e[i];
    
    // Boolean array to track used elements
    bool used[n + 1] = {false};
    
    // Process requests in reverse order
    for (int i = m - 1; i >= 0; --i) {
        if (!used[e[i]]) {
            used[e[i]] = true;
            cout << e[i] << '\n';
        }
    }
    
    // Print remaining elements
    for (int i = 1; i <= n; ++i) {
        if (!used[i]) {
            cout << i << '\n';
        }
    }
    
    return 0;
}
