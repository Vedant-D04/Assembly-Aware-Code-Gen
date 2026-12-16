#include <cstdio>
using namespace std;
int n, h[5000], p[5000];
int main() {
    scanf("%d", &n);
    for(int i = 0; i < n; i++) scanf("%d%d", &h[i], &p[i]);
    int ans = 0, sum = 0;
    for(int i = 0; i < n; i++) {
        int idx = -1;
        for(int j = 0; j < n; j++)
            if(h[j] <= sum && (idx == -1 || p[j] > p[idx])) idx = j;
        if(idx == -1) break;
        ans++;
        sum += p[idx];
        h[idx] = 1e9 + 1;
    }
    printf("%d\n", ans);
    return 0;
}
