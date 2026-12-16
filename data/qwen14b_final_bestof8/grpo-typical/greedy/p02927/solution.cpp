#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;

    for (int m = 1; m <= mm; ++m) {
        for (int d10 = 2; d10 <= min(9, m); ++d10) {
            if (m % d10 == 0) {
                int d1 = m / d10;
                if (d1 >= 2 && d1 <= 9) {
                    int d = d10 * 10 + d1;
                    if (d <= dd) {
                        ++sum;
                    }
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
