#include <iostream>
#include <set>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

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
            std::cout << S.size() << '\n';
        } else if (op == 1) {
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << '\n';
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
                std::cout << *it << '\n';
            }
        }
    }

    return 0;
}
