#include <iostream>
#include <vector>
#include <list>
#include <unordered_map>

int main() {
    int n, m;
    std::cin >> n >> m;
    
    std::list<int> sequence;
    for (int i = 1; i <= n; ++i) {
        sequence.push_back(i);
    }
    
    std::unordered_map<int, std::list<int>::iterator> positionMap;
    auto it = sequence.begin();
    for (int i = 1; i <= n; ++i) {
        positionMap[*it] = it;
        ++it;
    }
    
    for (int i = 0; i < m; ++i) {
        int e;
        std::cin >> e;
        if (positionMap.find(e) != positionMap.end()) {
            auto pos = positionMap[e];
            sequence.splice(sequence.begin(), sequence, pos);
        }
    }
    
    for (const auto& num : sequence) {
        std::cout << num << std::endl;
    }
    
    return 0;
}
