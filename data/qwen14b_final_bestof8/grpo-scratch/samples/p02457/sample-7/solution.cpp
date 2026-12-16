#include <iostream>
#include <set>

int main() {
    int q;
    std::cin >> q;

    std::set<int> S;

    for (int i = 0; i < q; ++i) {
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
            if (S.find(x) != S.end()) {
                S.erase(x);
            }
        } else if (operation == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            auto start = S.lower_bound(L);
            auto end = S.upper_bound(R);
            for (auto it = start; it != end; ++it) {
                std::cout << *it << std::endl;
            }
        }
    }

    return 0;
}
