#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;
    for (int m = 1; m <= mm; ++m) {
        for (int d = 1; d <= dd; ++d) {
            int d1 = d % 10;
            int d10 = d / 10;
            int product = d1 * d10;
            if (d1 >= 2 && d10 >= 2 && product == m) {
                ++sum;
            }
        }
    }
    printf("%d\n", sum);
    return 0;
}
