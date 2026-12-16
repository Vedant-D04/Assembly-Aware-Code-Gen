#include <cstdio>

int main() {
    int a, b, c, d, e, k;
    std::scanf("%d%d%d%d%d%d", &a, &b, &c, &d, &e, &k);
    
    if ((b - a > k) || (c - a > k) || (d - a > k) || (e - a > k) ||
        (c - b > k) || (d - b > k) || (e - b > k) ||
        (d - c > k) || (e - c > k) ||
        (e - d > k)) {
        std::printf(":\n");
    } else {
        std::printf("Yay!\n");
    }
    
    return 0;
}
