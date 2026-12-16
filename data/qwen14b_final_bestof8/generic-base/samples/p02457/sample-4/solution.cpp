#include <iostream>
#include <vector>
#include <set>

int main() {
    int q;
    std::cin >> q;

    std::set<int> S;
    while (q--) {
        int op, x, L, R;
        std::cin >> op;
        if (op == 0) {
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << "\n";
        } else if (op == 1) {
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << "\n";
        } else if (op == 2) {
            std::cin >> x;
            S.erase(x);
        } else {
            std::cin >> L >> R;
            for (auto it = S.lower_bound(L); it != S.upper_bound(R); ++it) {
                std::cout << *it << "\n";
            }
        }
    }

    return 0;
}
