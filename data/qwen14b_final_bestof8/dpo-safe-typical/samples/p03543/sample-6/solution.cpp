#include <cstdio>

int main() {
    int n;
    scanf("%d", &n);

    // Extract digits
    int d3 = n % 10;
    int d2 = (n / 10) % 10;
    int d1 = (n / 100) % 10;
    int d0 = n / 1000;

    // Check for three or more consecutive identical digits
    if ((d0 == d1 && d1 == d2) || (d1 == d2 && d2 == d3)) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}
