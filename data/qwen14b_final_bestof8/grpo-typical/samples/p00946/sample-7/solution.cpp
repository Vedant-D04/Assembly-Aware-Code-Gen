#include <iostream>
#include <vector>

using namespace std;

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

int main () {
    int n, m;
    cin >> n >> m;
    vector<int> requests(m);
    REP(i, 0, m) cin >> requests[i];
    
    vector<bool> used(n + 1, false);
    
    // Process requests in reverse order
    for (int i = m - 1; i >= 0; i--) {
        int val = requests[i];
        if (!used[val]) {
            used[val] = true;
            cout << val << '\n';
        }
    }
    
    // Print remaining unused elements in order
    REP(i, 1, n + 1) {
        if (!used[i]) {
            cout << i << '\n';
        }
    }
    
    return 0;
}
