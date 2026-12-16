#include <iostream>
#include <vector>

int main() {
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
        int op;
        std::cin >> op;
        if (op == 0) {
            int idx;
            std::cin >> idx;
            std::cout << ((state & (1ULL << idx)) ? 1 : 0) << '\n';
        } else {
            int m;
            std::cin >> m;
            uint64_t mask = masks[m];
            switch (op) {
                case 1: // set
                    state |= mask;
                    break;
                case 2: // clear
                    state &= ~mask;
                    break;
                case 3: // flip
                    state ^= mask;
                    break;
                case 4: // all
                    std::cout << ((state & mask) == mask) << '\n';
                    break;
                case 5: // any
                    std::cout << ((state & mask) != 0) << '\n';
                    break;
                case 6: // none
                    std::cout << ((state & mask) == 0) << '\n';
                    break;
                case 7: // count
                    std::cout << __builtin_popcountll(state & mask) << '\n';
                    break;
                case 8: // val
                    std::cout << (state & mask) << '\n';
                    break;
            }
        }
    }
    return 0;
}
