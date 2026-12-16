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
            std::cout << ((state & (1ULL << idx)) ? 1 : 0) << std::endl;
        } else {
            int m;
            std::cin >> m;
            if (op == 1) {
                state |= masks[m];
            } else if (op == 2) {
                state &= ~masks[m];
            } else if (op == 3) {
                state ^= masks[m];
            } else if (op == 4) {
                std::cout << (((state & masks[m]) == masks[m]) ? 1 : 0) << std::endl;
            } else if (op == 5) {
                std::cout << ((state & masks[m]) ? 1 : 0) << std::endl;
            } else if (op == 6) {
                std::cout << (((state & masks[m]) == 0) ? 1 : 0) << std::endl;
            } else if (op == 7) {
                int count = 0;
                for (int j = 0; j < 64; ++j) {
                    if ((state & (1ULL << j)) && (masks[m] & (1ULL << j))) {
                        ++count;
                    }
                }
                std::cout << count << std::endl;
            } else if (op == 8) {
                std::cout << (state & masks[m]) << std::endl;
            }
        }
    }

    return 0;
}
