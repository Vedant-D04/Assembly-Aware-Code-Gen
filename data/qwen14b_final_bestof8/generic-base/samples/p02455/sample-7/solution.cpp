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
            if (S.insert(x).second) {
                std::cout << S.size() << '\n';
            } else {
                std::cout << S.size() << '\n'; // x was already in the set
            }
        } else { // find
            std::cout << S.count(x) << '\n';
        }
    }

    return 0;
}
