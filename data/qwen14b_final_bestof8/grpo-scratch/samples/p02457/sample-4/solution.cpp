#include <iostream>
#include <set>
#include <vector>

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
            std::cout << (S.count(x) ? 1 : 0) << std::endl;
        } else if (op == 2) {
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (op == 3) {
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
