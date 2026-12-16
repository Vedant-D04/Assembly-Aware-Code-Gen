#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;

    for (int d10 = 2; d10 <= 9; ++d10) {
        for (int d1 = 2; d1 <= 9; ++d1) {
            int m = d1 * d10;
            if (m > mm) break; // Early exit if m exceeds mm
            if (m >= 1 && m <= mm) {
                int day = d10 * 10 + d1;
                if (day >= 1 && day <= dd) {
                    sum++;
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
