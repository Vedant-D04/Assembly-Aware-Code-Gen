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

    // Process each request and add to result if not already used
    for (int i = m - 1; i >= 0; --i) {
        if (used.find(e[i]) == used.end()) {
            used.insert(e[i]);
            result.push_back(e[i]);
        }
    }

    // Add remaining elements that were not requested
    for (int i = n; i >= 1; --i) {
        if (used.find(i) == used.end()) {
            result.push_back(i);
        }
    }

    // Print the result in reverse order
    for (int i = result.size() - 1; i >= 0; --i) {
        cout << result[i] << '\n';
    }

    return 0;
}
