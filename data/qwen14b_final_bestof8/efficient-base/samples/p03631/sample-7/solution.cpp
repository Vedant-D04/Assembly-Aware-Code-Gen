#include <cstdio>

int main() {
    int N;
    scanf("%d", &N);
    
    int hundreds = N / 100;
    int units = N % 10;
    
    if (hundreds == units) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }
    
    return 0;
}
