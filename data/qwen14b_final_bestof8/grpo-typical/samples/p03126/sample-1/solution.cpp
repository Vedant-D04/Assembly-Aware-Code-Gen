#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> r(m, 0);

    for (int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        for (int j = 0; j < k; ++j) {
            int food;
            std::cin >> food;
            r[food - 1]++;
        }
    }

    int c = 0;
    for (int i = 0; i < m; ++i) {
        if (r[i] == n) {
            c++;
        }
    }

    std::cout << c << '\n';

    return 0;
}
