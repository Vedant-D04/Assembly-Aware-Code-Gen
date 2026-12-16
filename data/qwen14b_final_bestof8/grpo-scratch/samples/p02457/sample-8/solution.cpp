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
        int op;
        std::cin >> op;
        if (op == 0) { // insert
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << '\n';
        } else if (op == 1) { // find
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << '\n';
        } else if (op == 2) { // delete
            int x;
            std::cin >> x;
            if (S.find(x) != S.end()) {
                S.erase(x);
            }
        } else if (op == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            auto it_left = S.lower_bound(L);
            auto it_right = S.upper_bound(R);
            for (auto it = it_left; it != it_right; ++it) {
                std::cout << *it << '\n';
            }
        }
    }

    return 0;
}
