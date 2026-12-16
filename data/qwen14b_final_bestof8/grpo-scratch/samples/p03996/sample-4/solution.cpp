#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M, Q;
    std::cin >> N >> M >> Q;
    
    std::vector<int> operations(Q);
    for(int i = 0; i < Q; ++i) {
        std::cin >> operations[i];
    }
    
    // Check if all operations are the same
    std::unordered_map<int, int> op_count;
    for(int op : operations) {
        op_count[op]++;
    }
    
    bool possible = true;
    for(auto& [op, count] : op_count) {
        if(count % N != 0) {
            possible = false;
            break;
        }
    }
    
    if(possible) {
        std::cout << "Yes";
    } else {
        std::cout << "No";
    }
    
    return 0;
}
