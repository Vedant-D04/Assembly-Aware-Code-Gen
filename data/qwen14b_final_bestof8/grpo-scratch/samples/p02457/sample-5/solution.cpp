#include <iostream>
#include <set>
#include <vector>

int main() {
    int q;
    std::cin >> q;
    std::set<int> S;

    while (q--) {
        int operation;
        std::cin >> operation;

        if (operation == 0) { // insert
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << std::endl;
        } else if (operation == 1) { // find
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << std::endl;
        } else if (operation == 2) { // delete
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (operation == 3) { // dump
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
