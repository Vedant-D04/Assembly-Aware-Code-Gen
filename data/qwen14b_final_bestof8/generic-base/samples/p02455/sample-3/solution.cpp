#include <iostream>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::unordered_set<int> s;
    for (int i = 0; i < q; ++i) {
        int op, x;
        std::cin >> op >> x;

        if (op == 0) {
            s.insert(x);
            std::cout << s.size() << '\n';
        } else if (op == 1) {
            std::cout << (s.find(x) != s.end()) << '\n';
        }
    }

    return 0;
}
