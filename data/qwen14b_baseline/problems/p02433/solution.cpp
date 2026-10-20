#include <iostream>
#include <list>
#include <vector>

int main() {
    int q;
    std::cin >> q;

    std::list<int> L;
    L.push_back(0); // END marker
    auto cursor = L.begin();

    while (q--) {
        int op;
        std::cin >> op;
        if (op == 0) {
            int x;
            std::cin >> x;
            cursor = L.insert(cursor, x);
        } else if (op == 1) {
            int d;
            std::cin >> d;
            if (d > 0) {
                while (d-- && cursor != --L.end()) {
                    ++cursor;
                }
            } else {
                while (d++ && cursor != L.begin()) {
                    --cursor;
                }
            }
        } else if (op == 2) {
            if (cursor != L.begin()) {
                cursor = L.erase(cursor);
            }
        }
    }

    for (auto it = L.begin(); it != L.end() && *it != 0; ++it) {
        std::cout << *it << '\n';
    }

    return 0;
}
