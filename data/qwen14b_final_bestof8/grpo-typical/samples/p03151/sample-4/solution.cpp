#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    long long asum = 0, bsum = 0;
    std::vector<int> need, amari;

    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        asum += a[i];
    }

    for (int i = 0; i < n; ++i) {
        std::cin >> b[i];
        bsum += b[i];
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }

    if (asum != bsum) {
        std::cout << -1 << '\n';
        return 0;
    }

    std::sort(amari.begin(), amari.end(), std::greater<int>());
    int ans = need.size();
    int needsum = 0;
    for (int v : need) {
        needsum += v;
    }

    int i = 0;
    while (needsum > 0 && i < amari.size()) {
        needsum -= amari[i++];
        if (needsum >= 0) {
            ans++;
        }
    }

    if (needsum > 0) {
        std::cout << -1 << '\n';
    } else {
        std::cout << ans << '\n';
    }

    return 0;
}
