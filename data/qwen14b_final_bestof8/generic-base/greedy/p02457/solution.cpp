#include <iostream>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::set<int> S;

    while (q--) {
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
            S.erase(x);
        } else if (op == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            auto it = S.lower_bound(L);
            while (it != S.end() && *it <= R) {
                std::cout << *it << '\n';
                ++it;
            }
        }
    }

    return 0;
}
