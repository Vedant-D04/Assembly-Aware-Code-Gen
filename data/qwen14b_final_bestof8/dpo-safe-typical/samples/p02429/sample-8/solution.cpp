#include <iostream>
#include <vector>

int main() {
    int n, k;
    std::vector<int> a(32);
    std::vector<int> b(32);

    std::cin >> n;
    std::cin >> k;

    for (int i = 0; i < k; ++i) {
        std::cin >> b[i];
    }

    for (int i = 0; i < (1 << k); ++i) {
        int cnt = 0;
        int mask = i;

        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                cnt |= (1 << b[j]);
            }
        }

        std::cout << cnt << ":";
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                std::cout << " " << b[j];
            }
        }
        std::cout << "\n";
    }

    return 0;
}
