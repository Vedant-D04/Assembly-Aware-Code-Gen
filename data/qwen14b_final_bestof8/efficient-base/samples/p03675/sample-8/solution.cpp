#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::scanf("%d", &n);
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::scanf("%d", &a[i]);
    }
    
    std::vector<int> b;
    b.reserve(n);
    
    for (int i = 0; i < n; ++i) {
        b.push_back(a[i]);
        std::reverse(b.begin(), b.end());
    }
    
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::printf(" ");
        std::printf("%d", b[i]);
    }
    std::printf("\n");
    
    return 0;
}
