#include <cstdio>
#include <algorithm>

int main() {
    int n;
    scanf("%d", &n);
    int prices[10];
    for (int i = 0; i < n; ++i) {
        scanf("%d", &prices[i]);
    }
    std::sort(prices, prices + n, std::greater<int>());
    int total = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0) {
            total += prices[i] / 2;
        } else {
            total += prices[i];
        }
    }
    printf("%d\n", total);
    return 0;
}
