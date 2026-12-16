#include <bits/stdc++.h>
using namespace std;

int main() {
    int mm, dd;
    scanf("%d%d", &mm, &dd);
    int sum = 0;

    for (int m = 1; m <= mm; ++m) {
        bool possible = false;
        for (int d = 1; d <= dd; ++d) {
            int d1 = d % 10;
            int d10 = d / 10;
            if (d1 >= 2 && d10 >= 2 && d1 * d10 == m) {
                sum++;
                possible = true;
            }
        }
        if (!possible) {
            // If no valid day was found for this month, skip further days
            dd = 0; // This will cause the inner loop to terminate
        }
    }

    printf("%d\n", sum);
    return 0;
}
