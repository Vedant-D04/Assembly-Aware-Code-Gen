#include <cstdio>
#include <algorithm>

int main() {
    int N;
    std::scanf("%d", &N);
    while (N--) {
        int a, b, c;
        std::scanf("%d %d %d", &a, &b, &c);
        int x = a * a, y = b * b, z = c * c;
        if (x + y == z || x + z == y || y + z == x) {
            std::printf("YES\n");
        } else {
            std::printf("NO\n");
        }
    }
    return 0;
}
