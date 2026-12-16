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
    REP (i, 0, m) cin >> e[i];
    unordered_set<int> used;
    vector<int> result;

    // Process each request
    for (int i = e.size() - 1; i >= 0; i--) {
        if (used.find(e[i]) == used.end()) {
            used.insert(e[i]);
            result.push_back(e[i]);
        }
    }

    // Add remaining elements that were not requested
    for (int i = n; i >= 1; i--) {
        if (used.find(i) == used.end()) {
            result.push_back(i);
        }
    }

    // Output the final sequence
    for (auto it = result.rbegin(); it != result.rend(); ++it) {
        cout << *it << '\n';
    }

    return 0;
}
