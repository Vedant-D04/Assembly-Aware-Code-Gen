#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;
    
    std::vector<int> sequence(n);
    for(int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }
    
    std::vector<bool> visited(n + 1, false);
    std::vector<int> result;
    
    while(m--) {
        int e;
        std::cin >> e;
        
        if(!visited[e]) {
            visited[e] = true;
            result.push_back(e);
        }
    }
    
    for(int i = 0; i < n; ++i) {
        if(!visited[sequence[i]]) {
            result.push_back(sequence[i]);
        }
    }
    
    for(int num : result) {
        std::cout << num << '\n';
    }
    
    return 0;
}
