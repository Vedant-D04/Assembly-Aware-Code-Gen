#include <iostream>
#include <unordered_set>

int main() {
    std::unordered_set<int> S;
    int q;
    std::cin >> q;

    for (int i = 0; i < q; ++i) {
        int operation, x;
        std::cin >> operation >> x;

        if (operation == 0) {
            // Insert operation
            if (S.find(x) == S.end()) {
                S.insert(x);
            }
            std::cout << S.size() << std::endl;
        } else if (operation == 1) {
            // Find operation
            std::cout << (S.find(x) != S.end()) << std::endl;
        }
    }

    return 0;
}
