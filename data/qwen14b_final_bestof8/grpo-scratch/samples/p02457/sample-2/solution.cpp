#include <iostream>
#include <set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::set<int> S;

    for (int i = 0; i < q; ++i) {
        int type;
        std::cin >> type;

        if (type == 0) { // insert
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << "\n";
        } else if (type == 1) { // find
            int x;
            std::cin >> x;
            std::cout << (S.count(x) ? 1 : 0) << "\n";
        } else if (type == 2) { // delete
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (type == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            auto itL = S.lower_bound(L);
            auto itR = S.upper_bound(R);
            for (auto it = itL; it != itR; ++it) {
                std::cout << *it << "\n";
            }
        }
    }

    return 0;
}
