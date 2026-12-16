#include <cstdio>
#include <cstring>

const int MAX_N = 300;

char s[MAX_N][MAX_N + 1];

int main() {
    int n, ans = 0;
    scanf("%d", &n);
    
    for (int i = 0; i < n; ++i) {
        scanf("%s", s[i]);
    }
    
    for (int A = 0; A < n; ++A) {
        for (int B = 0; B < n; ++B) {
            bool isValid = true;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (s[(i + A) % n][(j + B) % n] != s[(j + A) % n][(i + B) % n]) {
                        isValid = false;
                        break;
                    }
                }
                if (!isValid) break;
            }
            if (isValid) ans++;
        }
    }
    
    printf("%d\n", ans);
    
    return 0;
}
