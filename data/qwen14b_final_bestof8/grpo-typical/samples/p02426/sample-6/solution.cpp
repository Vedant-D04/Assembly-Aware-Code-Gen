#include <iostream>
#include <vector>
#include <bitset>

int main() {
    std::bitset<64> state;

    int n;
    std::cin >> n;
    std::vector<std::bitset<64>> mask(n);

    for (int j = 0; j < n; ++j) {
        int k;
        std::cin >> k;
        for (int b = 0; b < k; ++b) {
            int bit;
            std::cin >> bit;
            mask[j].set(bit);
        }
    }

    int q;
    std::cin >> q;

    while (q--) {
        int cmd, i;
        std::cin >> cmd >> i;
        switch (cmd) {
            case 0:
                std::cout << state.test(i) << '\n';
                break;
            case 1:
                state |= mask[i];
                break;
            case 2:
                state &= ~mask[i];
                break;
            case 3:
                state ^= mask[i];
                break;
            case 4:
                std::cout << ((state | ~mask[i]) == std::bitset<64>().flip()) << '\n';
                break;
            case 5:
                std::cout << (state & mask[i]).any() << '\n';
                break;
            case 6:
                std::cout << (state & mask[i]).none() << '\n';
                break;
            case 7:
                std::cout << (state & mask[i]).count() << '\n';
                break;
            case 8:
                std::cout << (state & mask[i]).to_ulong() << '\n';
                break;
        }
    }

    return 0;
}
