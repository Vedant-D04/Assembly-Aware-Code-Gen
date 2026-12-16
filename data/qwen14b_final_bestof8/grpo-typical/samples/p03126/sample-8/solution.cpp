#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;

    std::vector<int> r(m, 0);

    for(int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        std::vector<int> a(k);
        for(int j = 0; j < k; ++j) {
            std::cin >> a[j];
            --a[j]; // Adjust to zero-based index
        }
        for(int j = 0; j < k; ++j) {
            r[a[j]]++;
        }
    }

    int c = 0;
    for(int i = 0; i < m; ++i) {
        if(r[i] == n) {
            ++c;
        }
    }

    std::cout << c << '\n';

    return 0;
}
