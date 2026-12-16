#include <iostream>
#include <vector>
#include <bitset>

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
    while (q--) {
        int op;
        int m;
        std::cin >> op >> m;
        switch (op) {
            case 0: // test(i)
                std::cout << ((state & (1ULL << m)) ? 1 : 0) << '\n';
                break;
            case 1: // set(m)
                state |= masks[m];
                break;
            case 2: // clear(m)
                state &= ~masks[m];
                break;
            case 3: // flip(m)
                state ^= masks[m];
                break;
            case 4: // all(m)
                std::cout << ((state & masks[m]) == masks[m] ? 1 : 0) << '\n';
                break;
            case 5: // any(m)
                std::cout << ((state & masks[m]) != 0 ? 1 : 0) << '\n';
                break;
            case 6: // none(m)
                std::cout << ((state & masks[m]) == 0 ? 1 : 0) << '\n';
                break;
            case 7: // count(m)
                std::cout << __builtin_popcountll(state & masks[m]) << '\n';
                break;
            case 8: // val(m)
                std::cout << (state & masks[m]) << '\n';
                break;
        }
    }
    return 0;
}
