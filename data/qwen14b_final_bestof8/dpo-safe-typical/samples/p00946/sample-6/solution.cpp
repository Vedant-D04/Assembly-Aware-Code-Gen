#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long int lli;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> e(m, 0);
    vector<int> order(n);
    
    // Initialize the order vector with the sequence 1, 2, ..., n
    for(int i = 0; i < n; ++i) {
        order[i] = i + 1;
    }
    
    // Process each request
    for(int i = 0; i < m; ++i) {
        cin >> e[i];
        // Find the index of e[i] in the order vector
        auto it = find(order.begin(), order.end(), e[i]);
        if(it != order.end()) {
            // Move e[i] to the front
            int idx = distance(order.begin(), it);
            order.erase(it);
            order.insert(order.begin(), e[i]);
        }
    }
    
    // Output the final order
    for(int i = 0; i < n; ++i) {
        cout << order[i] << '\n';
    }
    
    return 0;
}
