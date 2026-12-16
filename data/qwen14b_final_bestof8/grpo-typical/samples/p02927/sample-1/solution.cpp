#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;
    
    for (int m = 1; m <= mm; ++m) {
        for (int d = 22; d <= min(99, m * 10 + 1); d += 10) {
            int d1 = d % 10;
            int d10 = d / 10;
            if (d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                sum++;
            }
        }
    }
    
    printf("%d\n", sum);
    return 0;
}
