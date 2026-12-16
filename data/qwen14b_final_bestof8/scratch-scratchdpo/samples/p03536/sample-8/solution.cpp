#include <stdio.h>
int a[5000], b[5000];
int main() {
    int n, x, y, i, j, t;
    scanf("%d", &n);
    for(i = 0; i < n; i ++) scanf("%d%d", a+i, b+i);
    for(i = 0; i < n; i ++)
        for(j = i + 1; j < n; j ++)
            if(a[i] > a[j]) {
                t = a[i];
                a[i] = a[j];
                a[j] = t;
                t = b[i];
                b[i] = b[j];
                b[j] = t;
            }
    x = 0;
    y = 0;
    for(i = 0; i < n; i ++)
        if(a[i] <= x) {
            x += b[i];
            y ++;
        }
    printf("%d\n", y);
    return 0;
}
