#include <cstdio>
#include <cstring>

using namespace std;

char s[600][301];

int main() {
    int n, ans = 0;
    
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) {
        scanf("%s", s[i]);
        strcpy(s[i + n], s[i]); // Copy each row to the bottom half
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            bool f = true;
            for (int k = 0; k < n && f; k++) {
                if (s[i + j][k] != s[i + k][j]) {
                    f = false;
                }
            }
            if (f) {
                ans += n;
            }
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
