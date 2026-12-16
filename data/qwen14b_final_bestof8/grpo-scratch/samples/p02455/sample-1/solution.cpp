#include <iostream>
#include <unordered_set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::unordered_set<int> S;

    for (int i = 0; i < q; ++i) {
        int operation, x;
        std::cin >> operation >> x;

        if (operation == 0) { // insert
            S.insert(x);
            std::cout << S.size() << std::endl;
        } else if (operation == 1) { // find
            std::cout << (S.find(x) != S.end()) << std::endl;
        }
    }

    return 0;
}
