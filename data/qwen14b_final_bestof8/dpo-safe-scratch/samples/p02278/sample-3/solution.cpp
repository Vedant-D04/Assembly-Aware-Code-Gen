#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<std::pair<int, int>> w(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> w[i].first;
        w[i].second = i;
    }
    
    // Sort the vector based on the values
    std::sort(w.begin(), w.end());
    
    std::vector<bool> visited(n, false);
    long long total_cost = 0;
    
    for (int i = 0; i < n; ++i) {
        if (visited[i] || w[i].second == i) {
            continue;
        }
        
        int cycle_size = 0;
        int x = i;
        
        while (!visited[x]) {
            visited[x] = true;
            x = w[x].second;
            ++cycle_size;
        }
        
        if (cycle_size > 0) {
            total_cost += (cycle_size - 1) * w[i].first;
        }
    }
    
    std::cout << total_cost << std::endl;
    return 0;
}
