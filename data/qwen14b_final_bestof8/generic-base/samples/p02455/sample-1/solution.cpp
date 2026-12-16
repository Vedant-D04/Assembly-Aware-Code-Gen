#include <iostream>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::unordered_set<int> S;
    int size = 0;

    while (q--) {
        int op, x;
        std::cin >> op >> x;

        if (op == 0) { // insert
            if (S.insert(x).second) {
                ++size;
            }
            std::cout << size << '\n';
        } else { // find
            std::cout << (S.count(x) ? 1 : 0) << '\n';
        }
    }

    return 0;
}
