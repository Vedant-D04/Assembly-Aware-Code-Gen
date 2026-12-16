#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    vector<int> sorted_w(n);
    unordered_map<int, int> index_map;
    
    // Read input and store the elements
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
        sorted_w[i] = w[i];
        index_map[w[i]] = i;
    }
    
    // Sort the array to determine the correct positions
    sort(sorted_w.begin(), sorted_w.end());
    
    // Min-heap to get the smallest element
    priority_queue<int, vector<int>, greater<int>> min_heap(w.begin(), w.end());
    
    long long total_cost = 0;
    
    for (int i = 0; i < n; ++i) {
        if (w[i] != sorted_w[i]) {
            // Find the smallest element that can be swapped with w[i]
            int smallest = min_heap.top();
            min_heap.pop();
            
            // Swap the elements
            int target_index = index_map[sorted_w[i]];
            w[target_index] = w[i];
            w[i] = smallest;
            
            // Update the index map
            index_map[smallest] = target_index;
            index_map[sorted_w[i]] = i;
            
            // Calculate the cost of the swap
            total_cost += w[i] + w[target_index];
        }
    }
    
    cout << total_cost << endl;
    
    return 0;
}
