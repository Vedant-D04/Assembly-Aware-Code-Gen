#include <iostream>
#include <set>

int main() {
    int q;
    std::cin >> q;
    
    std::set<int> S;
    
    while (q--) {
        int op;
        std::cin >> op;
        
        if (op == 0) {
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << std::endl;
        } else if (op == 1) {
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << std::endl;
        } else if (op == 2) {
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (op == 3) {
            int L, R;
            std::cin >> L >> R;
            auto it = S.lower_bound(L);
            while (it != S.end() && *it <= R) {
                std::cout << *it << std::endl;
                ++it;
            }
        }
    }
    
    return 0;
}
