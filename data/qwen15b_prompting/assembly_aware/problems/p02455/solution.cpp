#include <iostream>
#include <unordered_set>

int main() {
    int q;
    std::cin >> q;

    std::unordered_set<int> s;
    int current_size = 0;

    for (int i = 0; i < q; ++i) {
        int type, x;
        std::cin >> type >> x;

        if (type == 0) {
            s.insert(x);
            current_size++;
            std::cout << current_size << std::endl;
        } else {
            std::cout << (s.find(x) != s.end()) << std::endl;
        }
    }

    return 0;
}
