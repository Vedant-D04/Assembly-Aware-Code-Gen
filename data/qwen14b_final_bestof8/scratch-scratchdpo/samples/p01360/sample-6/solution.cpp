#include <cstdio>

int main() {
    int n;
    while (scanf("%d", &n), n != -1) {
        int cnt = 0;
        int prev = n;
        int step = 0;
        while (scanf("%d", &n) == 1 && n != -1) {
            if (prev == n) {
                cnt++;
            }
            prev = n;
        }
        printf("%d\n", cnt);
    }
    return 0;
}
