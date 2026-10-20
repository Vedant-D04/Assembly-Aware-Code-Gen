#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int q;
    std::cin >> q;
    while (q--) {
        int b, e, k;
        std::cin >> b >> e >> k;
        int count = 0;
        for (int i = b; i < e; ++i) {
            if (a[i] == k) {
                ++count;
            }
        }
        std::cout << count << std::endl;
    }

    return 0;
}
