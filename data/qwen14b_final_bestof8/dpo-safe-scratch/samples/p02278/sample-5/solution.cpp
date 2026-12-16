#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> w(n);
    std::vector<int> sorted_w(n);
    
    // Read input
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i];
        sorted_w[i] = w[i];
    }
    
    // Sort the array to get the target positions
    std::sort(sorted_w.begin(), sorted_w.end());
    
    // Map to store the current positions of elements
    std::map<int, int> position_map;
    for (int i = 0; i < n; ++i) {
        position_map[w[i]] = i;
    }
    
    long long min_cost = 0;
    
    // Iterate through the sorted array and calculate the minimum cost
    for (int i = 0; i < n; ++i) {
        if (sorted_w[i] == w[i]) {
            continue; // Element is already in the correct position
        }
        
        // Find the element that should be at position i
        int target_element = sorted_w[i];
        int target_position = position_map[target_element];
        
        // Swap the elements
        std::swap(w[i], w[target_position]);
        
        // Update the positions in the map
        position_map[w[i]] = target_position;
        position_map[w[target_position]] = i;
        
        // Add the cost of the swap to the total cost
        min_cost += w[i] + w[target_position];
    }
    
    std::cout << min_cost << std::endl;
    
    return 0;
}
