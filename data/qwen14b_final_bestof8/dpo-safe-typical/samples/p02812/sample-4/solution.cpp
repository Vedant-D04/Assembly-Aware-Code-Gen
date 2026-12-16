#include <cstdio>
#include <cstring>

const int MAXN = 50;

int main() {
    int n;
    char s[MAXN + 1];
    scanf("%d", &n);
    scanf("%s", s);
    
    int ans = 0;
    for(int i = 0; i <= n - 3; ++i) {
        if(s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C') {
            ++ans;
        }
    }
    
    printf("%d\n", ans);
    return 0;
}
