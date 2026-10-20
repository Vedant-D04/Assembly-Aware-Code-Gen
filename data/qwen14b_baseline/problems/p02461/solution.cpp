#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> M;
    int q;
    std::cin >> q;

    while (q--) {
        int op;
        std::cin >> op;

        if (op == 0) {
            std::string key;
            int x;
            std::cin >> key >> x;
            M[key] = x;
        } else if (op == 1) {
            std::string key;
            std::cin >> key;
            auto it = M.find(key);
            if (it != M.end()) {
                std::cout << it->second << std::endl;
            } else {
                std::cout << 0 << std::endl;
            }
        } else if (op == 2) {
            std::string key;
            std::cin >> key;
            M.erase(key);
        } else if (op == 3) {
            std::string L, R;
            std::cin >> L >> R;
            auto start = M.lower_bound(L);
            auto end = M.upper_bound(R);

            for (auto it = start; it != end; ++it) {
                std::cout << it->first << " " << it->second << std::endl;
            }
        }
    }

    return 0;
}
