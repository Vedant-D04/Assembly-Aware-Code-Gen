#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;
    
    // Restructure the loop to minimize multiplications and divisions
    for (int d = 22; d <= min(99, dd); d += 10) {
        int d1 = d % 10;
        int d10 = d / 10;
        if (d1 >= 2 && d10 >= 2) {
            int product = d1 * d10;
            if (product <= mm) {
                sum += mm / product;
            }
        }
    }
    
    printf("%d\n", sum);
    return 0;
}
