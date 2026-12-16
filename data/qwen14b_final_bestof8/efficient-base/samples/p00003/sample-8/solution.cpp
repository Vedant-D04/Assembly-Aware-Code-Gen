#include <cstdio>
#include <algorithm>

int main() {
    int N;
    std::scanf("%d", &N);
    while (N--) {
        int a, b, c;
        std::scanf("%d %d %d", &a, &b, &c);
        int max_side = std::max({a, b, c});
        int sum_squares = a * a + b * b + c * c - max_side * max_side;
        if (max_side * max_side == sum_squares) {
            std::printf("YES\n");
        } else {
            std::printf("NO\n");
        }
    }
    return 0;
}
