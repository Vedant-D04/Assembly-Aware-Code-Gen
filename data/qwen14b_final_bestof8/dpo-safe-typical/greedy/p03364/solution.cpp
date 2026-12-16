#include <cstdio>
#include <cstring>

using namespace std;

const int MAXN = 300;
char s[MAXN][MAXN];

int main() {
    int n, ans = 0;
    scanf("%d", &n);
    
    for (int i = 0; i < n; ++i) {
        scanf("%s", s[i]);
    }
    
    for (int a = 0; a < n; ++a) {
        for (int b = 0; b < n; ++b) {
            bool isGood = true;
            for (int i = 0; i < n && isGood; ++i) {
                for (int j = 0; j < n && isGood; ++j) {
                    if (s[(i + a) % n][j] != s[j][(i + b) % n]) {
                        isGood = false;
                    }
                }
            }
            if (isGood) {
                ans++;
            }
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
