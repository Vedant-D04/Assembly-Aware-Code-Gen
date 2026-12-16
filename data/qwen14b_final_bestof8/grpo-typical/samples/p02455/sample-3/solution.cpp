#include <iostream>
#include <unordered_set>
#include <string>
#include <sstream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::unordered_set<int> S;

    for (int i = 0; i < q; ++i) {
        std::string line;
        std::getline(std::cin, line);
        std::istringstream iss(line);
        int query, x;
        iss >> query >> x;

        if (query == 0) {
            auto it = S.insert(x);
            if (it.second) {
                std::cout << S.size() << '\n';
            }
        } else {
            std::cout << (S.find(x) != S.end()) << '\n';
        }
    }

    return 0;
}
