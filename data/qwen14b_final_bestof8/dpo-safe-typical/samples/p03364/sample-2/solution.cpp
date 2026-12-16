#include <cstdio>

using namespace std;

char s[600][301];

int main() {
    int n, ans = 0, i, j, k;
    
    scanf("%d", &n);
    
    for (i = 0; i < n; i++) scanf("%s", s[i]);
    
    // Duplicate the input matrix to handle wrap-around
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            s[i + n][j] = s[i][j];
            s[i][j + n] = s[i][j];
        }
    }
    
    // Check all possible pairs of (A, B)
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            bool f = true;
            
            for (k = 0; k < n && f; k++) {
                if (s[k + i][k + j] != s[k + j][k + i]) {
                    f = false;
                }
            }
            
            if (f) ans++;
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
