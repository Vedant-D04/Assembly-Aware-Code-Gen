#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    int N, M, Q;
    std::cin >> N >> M >> Q;
    std::vector<int> operations(Q);
    for(int i = 0; i < Q; ++i){
        std::cin >> operations[i];
    }

    std::unordered_map<int, int> freq;
    for(int op : operations){
        ++freq[op];
    }

    bool possible = true;
    for(const auto& [num, count] : freq){
        if(count % N != 0){
            possible = false;
            break;
        }
    }

    std::cout << (possible ? "Yes" : "No") << std::endl;
    return 0;
}
