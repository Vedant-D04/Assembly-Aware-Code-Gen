#include <iostream>
#include <cstdio>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    scanf("%d", &n);

    while (n--) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);

        // Ensure a <= b <= c
        if (a > b) swap(a, b);
        if (a > c) swap(a, c);
        if (b > c) swap(b, c);

        // Check Pythagorean theorem
        if (a * a + b * b == c * c) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }

    return 0;
}
