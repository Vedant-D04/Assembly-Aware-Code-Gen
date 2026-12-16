#include <iostream>
#include <vector>
#include <bitset>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<uint64_t> masks(n);
    for (int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        uint64_t mask = 0;
        for (int j = 0; j < k; ++j) {
            int b;
            std::cin >> b;
            mask |= (1ULL << b);
        }
        masks[i] = mask;
    }

    int q;
    std::cin >> q;
    uint64_t state = 0;
    for (int i = 0; i < q; ++i) {
        int op, m;
        std::cin >> op >> m;
        if (op == 0) {
            std::cout << ((state & (1ULL << m)) ? 1 : 0) << '\n';
        } else if (op == 1) {
            state |= masks[m];
        } else if (op == 2) {
            state &= ~masks[m];
        } else if (op == 3) {
            state ^= masks[m];
        } else if (op == 4) {
            std::cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
        } else if (op == 5) {
            std::cout << ((state & masks[m]) ? 1 : 0) << '\n';
        } else if (op == 6) {
            std::cout << ((state & masks[m]) == 0 ? 1 : 0) << '\n';
        } else if (op == 7) {
            std::cout << __builtin_popcountll(state & masks[m]) << '\n';
        } else if (op == 8) {
            std::cout << (state & masks[m]) << '\n';
        }
    }

    return 0;
}
