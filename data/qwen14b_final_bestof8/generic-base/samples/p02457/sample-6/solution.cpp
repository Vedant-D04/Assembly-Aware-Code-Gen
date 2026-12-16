#include <iostream>
#include <set>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::set<int> s;

    while (q--) {
        int type;
        std::cin >> type;
        if (type == 0) {
            int x;
            std::cin >> x;
            s.insert(x);
            std::cout << s.size() << '\n';
        } else if (type == 1) {
            int x;
            std::cin >> x;
            std::cout << (s.find(x) != s.end()) << '\n';
        } else if (type == 2) {
            int x;
            std::cin >> x;
            s.erase(x);
        } else if (type == 3) {
            int L, R;
            std::cin >> L >> R;
            auto it_start = s.lower_bound(L);
            auto it_end = s.upper_bound(R);
            for (auto it = it_start; it != it_end; ++it) {
                std::cout << *it << '\n';
            }
        }
    }

    return 0;
}
