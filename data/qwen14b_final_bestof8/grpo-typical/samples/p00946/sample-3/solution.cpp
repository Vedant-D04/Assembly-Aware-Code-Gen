#include <iostream>
#include <vector>
#include <unordered_set>

#define REP(i, a, b) for(int i = int(a); i < int(b); ++i)

using namespace std;

typedef long long int lli;

int main() {
    int n, m;
    cin >> n >> m;
    
    // Read all requests into a vector
    vector<int> e(m);
    REP(i, 0, m) cin >> e[i];
    
    // Use unordered_set for O(1) average time complexity for insertions and lookups
    unordered_set<int> used;
    vector<int> result;
    
    // Process requests in reverse order
    for (int i = m - 1; i >= 0; --i) {
        int num = e[i];
        if (used.find(num) == used.end()) {
            used.insert(num);
            result.push_back(num);
        }
    }
    
    // Add remaining numbers in the original order
    for (int i = 1; i <= n; ++i) {
        if (used.find(i) == used.end()) {
            result.push_back(i);
        }
    }
    
    // Output the final sequence
    for (int num : result) {
        cout << num << '\n';
    }
    
    return 0;
}
