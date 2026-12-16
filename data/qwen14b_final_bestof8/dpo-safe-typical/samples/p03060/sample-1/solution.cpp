#include <cstdio>

int main() {
    int n;
    scanf("%d", &n);
    
    int v[20], c[20];
    for (int i = 0; i < n; ++i) {
        scanf("%d", &v[i]);
    }
    for (int i = 0; i < n; ++i) {
        scanf("%d", &c[i]);
    }
    
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (v[i] > c[i]) {
            ans += v[i] - c[i];
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
