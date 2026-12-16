#include <cstdio>

using namespace std;

char s[300][300];

int main() {
    int n, ans = 0, i, j, k;
    
    scanf("%d", &n);
    
    for (i = 0; i < n; i++) scanf("%s", s[i]);
    
    for (i = 0; i < n; i++) {
        bool f = true;
        
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k++) {
                if (s[(i + j) % n][k] != s[(i + k) % n][j]) {
                    f = false;
                    break;
                }
            }
            if (!f) break;
        }
        
        if (f) ans += n;
    }
    
    printf("%d\n", ans);
    
    return 0;
}
