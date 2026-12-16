#include <cstdio>
#include <vector>
#include <algorithm>

#define MAXN 100005

int main() {
    int n;
    scanf("%d", &n);

    long long a[MAXN], b[MAXN], need[MAXN], amari[MAXN];
    long long asum = 0, bsum = 0;
    int need_size = 0, amari_size = 0;

    for(int i = 0; i < n; ++i) {
        scanf("%lld", &a[i]);
        asum += a[i];
    }

    long long needsum = 0;
    for(int i = 0; i < n; ++i) {
        scanf("%lld", &b[i]);
        bsum += b[i];
        if (a[i] < b[i]) {
            need[need_size++] = b[i] - a[i];
            needsum += b[i] - a[i];
        } else if (a[i] > b[i]) {
            amari[amari_size++] = a[i] - b[i];
        }
    }

    if (asum != bsum) {
        printf("-1\n");
        return 0;
    }

    std::sort(amari, amari + amari_size, std::greater<long long>());

    int ans = need_size;

    for(int i = 0; i < amari_size; ++i) {
        if (needsum > 0) {
            ans++;
            needsum -= amari[i];
        } else {
            break;
        }
    }

    if (needsum > 0) {
        printf("-1\n");
    } else {
        printf("%d\n", ans);
    }

    return 0;
}
