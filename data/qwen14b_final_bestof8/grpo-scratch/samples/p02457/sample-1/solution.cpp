#include <iostream>
#include <set>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::set<int> S;

    for (int i = 0; i < q; ++i) {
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
            auto itL = S.lower_bound(L);
            auto itR = S.upper_bound(R);
            for (auto it = itL; it != itR; ++it) {
                std::cout << *it << std::endl;
            }
        }
    }

    return 0;
}
