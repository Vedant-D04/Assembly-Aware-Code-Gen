#include <iostream>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::unordered_set<int> S;
    while (q--) {
        int op, x;
        std::cin >> op >> x;

        if (op == 0) { // insert
            auto [it, inserted] = S.insert(x);
            std::cout << S.size() << '\n';
        } else if (op == 1) { // find
            std::cout << (S.find(x) != S.end()) << '\n';
        }
    }

    return 0;
}
