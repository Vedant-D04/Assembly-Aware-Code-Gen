#include <cstdio>

int main() {
    int x, y;
    scanf("%d %d", &x, &y);
    if (x < y) {
        int temp = x;
        x = y;
        y = temp;
    }
    while (y > 0) {
        int r = x % y;
        x = y;
        y = r;
    }
    printf("%d\n", x);
    return 0;
}
