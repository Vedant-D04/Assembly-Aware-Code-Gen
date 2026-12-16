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
    
    uint64_t state = 0;
    int q;
    std::cin >> q;
    
    while (q--) {
        int op;
        uint64_t arg;
        std::cin >> op >> arg;
        
        switch (op) {
            case 0: // test(i)
                std::cout << ((state & (1ULL << arg)) ? 1 : 0) << '\n';
                break;
            case 1: // set(m)
                state |= masks[arg];
                break;
            case 2: // clear(m)
                state &= ~masks[arg];
                break;
            case 3: // flip(m)
                state ^= masks[arg];
                break;
            case 4: // all(m)
                std::cout << ((state & masks[arg]) == masks[arg] ? 1 : 0) << '\n';
                break;
            case 5: // any(m)
                std::cout << ((state & masks[arg]) != 0 ? 1 : 0) << '\n';
                break;
            case 6: // none(m)
                std::cout << ((state & masks[arg]) == 0 ? 1 : 0) << '\n';
                break;
            case 7: // count(m)
                std::cout << std::bitset<64>(state & masks[arg]).count() << '\n';
                break;
            case 8: // val(m)
                std::cout << (state & masks[arg]) << '\n';
                break;
        }
    }
    
    return 0;
}
