#include <iostream>
#include <unordered_set>

int main() {
    int q;
    std::cin >> q;

    std::unordered_set<int> S;

    int query, x;

    for (int i = 0; i < q; i++) {
        std::cin >> query >> x;
        if (query == 0) {
            auto result = S.insert(x);
            if (result.second) {
                std::cout << S.size() << '\n';
            } else {
                std::cout << S.size() << '\n'; // If insertion fails, size remains the same
            }
        } else {
            if (S.find(x) != S.end()) {
                std::cout << 1 << '\n';
            } else {
                std::cout << 0 << '\n';
            }
        }
    }

    return 0;
}
