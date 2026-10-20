#include <iostream>
#include <unordered_map>
#include <string>

int main() {
    std::unordered_map<std::string, int> M;
    int q;
    std::cin >> q;

    while (q--) {
        int operation;
        std::string key;
        std::cin >> operation >> key;

        if (operation == 0) {
            // Insert operation
            int x;
            std::cin >> x;
            M[key] = x;
        } else if (operation == 1) {
            // Get operation
            if (M.find(key) != M.end()) {
                std::cout << M[key] << std::endl;
            } else {
                std::cout << 0 << std::endl;
            }
        } else if (operation == 2) {
            // Delete operation
            M.erase(key);
        }
    }

    return 0;
}
