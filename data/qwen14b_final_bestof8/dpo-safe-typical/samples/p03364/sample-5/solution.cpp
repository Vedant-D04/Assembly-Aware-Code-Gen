#include <cstdio>

using namespace std;

char s[301][301];

int main() {
    int n, ans = 0;
    
    scanf("%d", &n);
    
    for (int i = 0; i < n; i++) scanf("%s", s[i]);
    
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            bool good = true;
            for (int i = 0; i < n && good; i++) {
                for (int j = 0; j < n && good; j++) {
                    if (s[(i + a) % n][j] != s[i][(j + b) % n]) {
                        good = false;
                    }
                }
            }
            if (good) ans++;
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
