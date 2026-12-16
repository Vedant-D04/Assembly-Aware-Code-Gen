#include <cstdio>
int main() {
    int n;
    scanf("%d", &n);
    if (n / 100 == n % 10) puts("Yes");
    else puts("No");
}
