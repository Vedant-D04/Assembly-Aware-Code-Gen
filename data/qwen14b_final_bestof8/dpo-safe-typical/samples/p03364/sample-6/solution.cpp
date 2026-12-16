#include <cstdio>
#include <cstring>

using namespace std;

char s[600][301];

int main() {
    int n, ans = 0;
    
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) scanf("%s", s[i]);
    
    for (int i = 0; i < n; i++) {
        memcpy(s[i + n], s[i], n);
    }
    
    for (int i = 0; i < n; i++) {
        bool f = true;
        
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                if (s[i + j][k] != s[i + k][j]) {
                    f = false;
                    break;
                }
            }
        }
        
        if (f) ans += n;
    }
    
    printf("%d\n", ans);
    
    return 0;
}
