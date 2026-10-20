#include <iostream>
#include <set>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;

    std::set<int> S;
    std::vector<int> dump_buffer;

    while (q--) {
        int op;
        std::cin >> op;

        if (op == 0) { // insert
            int x;
            std::cin >> x;
            S.insert(x);
            std::cout << S.size() << '\n';
        } else if (op == 1) { // find
            int x;
            std::cin >> x;
            std::cout << (S.find(x) != S.end()) << '\n';
        } else if (op == 2) { // delete
            int x;
            std::cin >> x;
            S.erase(x);
        } else if (op == 3) { // dump
            int L, R;
            std::cin >> L >> R;
            auto it_L = S.lower_bound(L);
            auto it_R = S.upper_bound(R);
            dump_buffer.clear();
            for (auto it = it_L; it != it_R; ++it) {
                dump_buffer.push_back(*it);
            }
            std::sort(dump_buffer.begin(), dump_buffer.end());
            for (int num : dump_buffer) {
                std::cout << num << '\n';
            }
        }
    }

    return 0;
}
