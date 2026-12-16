#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<long long> a(n), b(n);
    long long asum = 0, bsum = 0;
    
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        asum += a[i];
    }
    
    for (int i = 0; i < n; ++i) {
        std::cin >> b[i];
        bsum += b[i];
    }
    
    if (asum != bsum) {
        std::cout << -1 << '\n';
        return 0;
    }
    
    std::vector<long long> need, amari;
    
    for (int i = 0; i < n; ++i) {
        if (a[i] < b[i]) {
            need.push_back(b[i] - a[i]);
        } else if (a[i] > b[i]) {
            amari.push_back(a[i] - b[i]);
        }
    }
    
    std::sort(amari.begin(), amari.end(), std::greater<long long>());
    
    long long needsum = std::accumulate(need.begin(), need.end(), 0LL);
    int ans = need.size();
    
    for (long long x : amari) {
        if (needsum > 0) {
            needsum -= x;
            ++ans;
        } else {
            break;
        }
    }
    
    if (needsum > 0) {
        std::cout << -1 << '\n';
    } else {
        std::cout << ans << '\n';
    }
    
    return 0;
}
