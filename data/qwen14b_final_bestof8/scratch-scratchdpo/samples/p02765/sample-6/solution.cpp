#include <stdio.h>

int main() {
    int N, R;
    scanf("%d %d", &N, &R);
    
    if (N >= 10) {
        printf("%d\n", R);
    } else {
        int deduction = 100 * (10 - N);
        printf("%d\n", R + deduction);
    }
    
    return 0;
}
