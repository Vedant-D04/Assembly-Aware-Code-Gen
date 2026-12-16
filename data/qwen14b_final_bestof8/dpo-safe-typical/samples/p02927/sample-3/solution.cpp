#include <bits/stdc++.h>
using namespace std;

int main() {
    int M, D;
    scanf("%d%d", &M, &D);

    int sum = 0;
    for(int m = 1; m <= M; ++m) {
        for(int d1 = 2; d1 <= 9; ++d1) {
            if(m % d1 == 0) {
                int d10 = m / d1;
                if(d10 >= 2 && d10 < 10) {
                    int d = d10 * 10 + d1;
                    if(d <= D) {
                        sum++;
                    }
                }
            }
        }
    }

    printf("%d\n", sum);
    return 0;
}
