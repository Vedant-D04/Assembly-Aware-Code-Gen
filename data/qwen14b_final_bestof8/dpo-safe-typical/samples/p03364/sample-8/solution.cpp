#include <cstdio>
using namespace std;

char s[300][300];

int main() {
    int n, ans = 0;
    scanf("%d", &n);
    
    for (int i = 0; i < n; ++i) {
        scanf("%s", s[i]);
    }
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            bool f = true;
            
            for (int k = 0; k < n; k += 4) {
                if (k + 3 < n) {
                    if (s[(i + j + k) % n][(i + k) % n] != s[(i + k) % n][(i + j + k) % n] ||
                        s[(i + j + k + 1) % n][(i + k + 1) % n] != s[(i + k + 1) % n][(i + j + k + 1) % n] ||
                        s[(i + j + k + 2) % n][(i + k + 2) % n] != s[(i + k + 2) % n][(i + j + k + 2) % n] ||
                        s[(i + j + k + 3) % n][(i + k + 3) % n] != s[(i + k + 3) % n][(i + j + k + 3) % n]) {
                        f = false;
                        break;
                    }
                } else {
                    for (; k < n; ++k) {
                        if (s[(i + j + k) % n][(i + k) % n] != s[(i + k) % n][(i + j + k) % n]) {
                            f = false;
                            break;
                        }
                    }
                }
            }
            
            if (f) ans++;
        }
    }
    
    printf("%d\n", ans);
    return 0;
}
