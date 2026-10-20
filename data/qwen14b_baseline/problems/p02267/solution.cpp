#include <iostream>
#include <unordered_set>

int main() {
    int n;
    std::cin >> n;
    
    std::unordered_set<int> setS;
    for (int i = 0; i < n; ++i) {
        int num;
        std::cin >> num;
        setS.insert(num);
    }
    
    int q;
    std::cin >> q;
    
    int count = 0;
    for (int i = 0; i < q; ++i) {
        int num;
        std::cin >> num;
        if (setS.find(num) != setS.end()) {
            ++count;
        }
    }
    
    std::cout << count << std::endl;
    
    return 0;
}
