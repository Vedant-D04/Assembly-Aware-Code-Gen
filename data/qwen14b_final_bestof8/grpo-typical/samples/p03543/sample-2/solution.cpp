#include <cstdio>

int main() {
    int n;
    scanf("%d", &n);

    int d1 = n / 1000;
    int d2 = (n / 100) % 10;
    int d3 = (n / 10) % 10;
    int d4 = n % 10;

    if ((d1 == d2 && d2 == d3) || (d2 == d3 && d3 == d4)) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}
