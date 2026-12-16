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
    for (int i = 0; i < q; ++i) {
        int op, m;
        std::cin >> op >> m;
        if (op == 0) {
            // test(i)
            int i;
            std::cin >> i;
            std::cout << ((masks[m] & (1ULL << i)) ? 1 : 0) << "\n";
        } else if (op == 1) {
            // set(m)
            masks[m] |= masks[m];
        } else if (op == 2) {
            // clear(m)
            masks[m] &= ~masks[m];
        } else if (op == 3) {
            // flip(m)
            masks[m] ^= masks[m];
        } else if (op == 4) {
            // all(m)
            std::cout << ((masks[m] & masks[m]) == masks[m] ? 1 : 0) << "\n";
        } else if (op == 5) {
            // any(m)
            std::cout << ((masks[m] & masks[m]) != 0 ? 1 : 0) << "\n";
        } else if (op == 6) {
            // none(m)
            std::cout << ((masks[m] & masks[m]) == 0 ? 1 : 0) << "\n";
        } else if (op == 7) {
            // count(m)
            std::cout << __builtin_popcountll(masks[m] & masks[m]) << "\n";
        } else if (op == 8) {
            // val(m)
            std::cout << masks[m] << "\n";
        }
    }
    return 0;
}
