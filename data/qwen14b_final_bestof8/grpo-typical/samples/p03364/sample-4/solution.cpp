#include <cstdio>

using namespace std;

char s[600][301];

int main() {
    int n, ans = 0, i, j, k, a, b;
    
    scanf("%d", &n);
    
    for (i = 0; i < n; i++) scanf("%s", s[i]);
    
    for (a = 0; a < n; a++) {
        for (b = 0; b < n; b++) {
            bool f = true;
            for (i = 0; i < n; i++) {
                for (j = 0; j < n; j++) {
                    if (s[(i + a) % n][(j + b) % n] != s[(i + b) % n][(j + a) % n]) {
                        f = false;
                        break;
                    }
                }
                if (!f) break;
            }
            if (f) ans++;
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
