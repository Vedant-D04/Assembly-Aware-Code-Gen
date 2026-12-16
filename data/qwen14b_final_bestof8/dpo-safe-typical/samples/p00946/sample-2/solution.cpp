#include <iostream>
#include <vector>
#include <unordered_set>

#define REP(i,a,b) for(int i=int(a);i<int(b);i++)

using namespace std;

typedef long long int lli;

int main () {
    int n, m;
    cin >> n >> m;
    vector<int> e(m, 0);
    unordered_set<int> used;
    
    REP (i, 0, m) {
        cin >> e[i];
        used.insert(e[i]);
    }
    
    vector<int> result;
    result.reserve(n);
    
    // Add elements from the requests to the result
    for (int i = m - 1; i >= 0; i--) {
        if (used.count(e[i]) > 0) {
            result.push_back(e[i]);
            used.erase(e[i]);
        }
    }
    
    // Add remaining elements not in the requests
    for (int i = n; i >= 1; i--) {
        if (used.count(i) == 0) {
            result.push_back(i);
        }
    }
    
    // Print the result in reverse order
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        cout << *it << '\n';
    }
    
    return 0;
}
