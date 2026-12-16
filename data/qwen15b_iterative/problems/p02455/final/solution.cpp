#include <iostream>
#include <unordered_set>

int main() {
    int q;
    std::cin >> q;

    std::unordered_set<int> S;
    int count = 0;

    for (int i = 0; i < q; ++i) {
        int type;
        std::cin >> type;
        if (type == 0) {
            int x;
            std::cin >> x;
            S.insert(x);
            count++;
            std::cout << count << std::endl;
        } else {
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << std::endl;
        }
    }

    return 0;
}
