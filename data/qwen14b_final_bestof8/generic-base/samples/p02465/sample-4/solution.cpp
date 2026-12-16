#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }
    std::cin >> m;
    std::vector<int> b(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> b[i];
    }

    int ai = 0, bi = 0;
    while (ai < n && bi < m) {
        if (a[ai] < b[bi]) {
            std::cout << a[ai] << '\n';
            ++ai;
        } else if (a[ai] > b[bi]) {
            ++bi;
        } else {
            ++ai;
            ++bi;
        }
    }
    while (ai < n) {
        std::cout << a[ai] << '\n';
        ++ai;
    }

    return 0;
}
