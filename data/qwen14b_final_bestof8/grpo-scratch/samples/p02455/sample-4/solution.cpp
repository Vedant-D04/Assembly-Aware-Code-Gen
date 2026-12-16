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

        if (operation == 0) {
            // Insert operation
            S.insert(x);
            std::cout << S.size() << "\n";
        } else if (operation == 1) {
            // Find operation
            std::cout << (S.find(x) != S.end()) << "\n";
        }
    }

    return 0;
}
