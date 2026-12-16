#include <cstdio>

int main() {
    int M, D;
    scanf("%d %d", &M, &D);
    
    int count = 0;
    for(int m = 1; m <= M; ++m) {
        for(int d = 22; d <= D && d <= 99; ++d) {
            int d10 = d / 10;
            int d1 = d % 10;
            if(d1 >= 2 && d10 * d1 == m) {
                ++count;
            }
        }
    }
    
    printf("%d\n", count);
    return 0;
}
