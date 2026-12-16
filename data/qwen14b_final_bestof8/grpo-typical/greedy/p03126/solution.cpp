#include <iostream>
#include <vector>
#include <bitset>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<std::bitset<30>> likes(n);
    std::bitset<30> common;

    for (int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        likes[i].reset();
        for (int j = 0; j < k; ++j) {
            int food;
            std::cin >> food;
            likes[i].set(food - 1);
        }
        if (i == 0) {
            common = likes[i];
        } else {
            common &= likes[i];
        }
    }

    int count = common.count();
    std::cout << count << '\n';

    return 0;
}
