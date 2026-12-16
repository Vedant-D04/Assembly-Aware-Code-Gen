#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }
    
    // Create a vector of pairs (value, index)
    vector<pair<int, int>> indexed_w(n);
    for (int i = 0; i < n; ++i) {
        indexed_w[i] = {w[i], i};
    }
    
    // Sort the vector of pairs by value
    sort(indexed_w.begin(), indexed_w.end());
    
    long long cost = 0;
    
    // Track which elements have been placed correctly
    vector<bool> placed(n, false);
    
    for (int i = 0; i < n; ++i) {
        if (!placed[i]) {
            int cycle_size = 0;
            int j = i;
            
            while (!placed[j]) {
                placed[j] = true;
                j = indexed_w[j].second;
                cycle_size++;
            }
            
            // If there is a cycle of size k, it takes k-1 swaps to sort it
            if (cycle_size > 1) {
                cost += w[indexed_w[i].first];
            }
        }
    }
    
    cout << cost << endl;
    
    return 0;
}
