#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

const int N = 100010;
int n, a[N], b[N];

bool check(int x) {
    int cnt = 0;
    for (int i = 0, j = 0; i < n; ++i) {
        while (j <= i && a[j] < x) ++j;
        cnt += i - j + 1;
    }
    return cnt >= (n * (n + 1)) / 2;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) scanf("%d", &a[i]), b[i] = a[i];
    sort(b, b + n);
    int l = 0, r = n;
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (check(b[mid])) l = mid;
        else r = mid - 1;
    }
    printf("%d\n", b[l]);
    return 0;
}
