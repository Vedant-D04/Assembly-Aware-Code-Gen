#include <cstdio>

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    
    // Early exit if there are no valid days for Product Days
    if (dd < 22) {
        printf("0\n");
        return 0;
    }

    int sum = 0;
    for (int m = 1; m <= mm; ++m) {
        for (int d = 22; d <= dd; ++d) {
            int d1 = d % 10;
            int d10 = d >> 4; // Get the tens digit using bitwise shift
            if (d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                ++sum;
            }
        }
    }
    printf("%d\n", sum);
    return 0;
}
