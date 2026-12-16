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
        if (op == 0) { // insert
            int x;
            std::cin >> x;
            auto it = S.insert(x);
            std::cout << S.size() << "\n";
        } else if (op == 1) { // find
            int x;
            std::cin >> x;
            std::cout << (S.count(x) ? 1 : 0) << "\n";
        } else if (op == 2) { // delete
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (op == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            for (auto it = S.lower_bound(L); it != S.end() && *it <= R; ++it) {
                std::cout << *it << "\n";
            }
        }
    }

    return 0;
}
