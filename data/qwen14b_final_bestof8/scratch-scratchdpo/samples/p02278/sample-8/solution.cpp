#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n;
    scanf("%d", &n);
    int w[n];
    for(int i=0; i<n; i++) {
        scanf("%d", &w[i]);
    }
    qsort(w, n, sizeof(int), compare);
    int cost = 0;
    for(int i=0; i<n/2; i++) {
        cost += (w[i] + w[n-i-1]);
    }
    printf("%d\n", cost);
    return 0;
}
