#include <cstdio>
#include <cstring>
int n, m, f[2000000];
char s[40];

int main(){
    scanf("%d%s", &n, s);
    for(int i = 0; i < (1 << n); ++i){
        int x = i, y = (1 << n) - 1 - i;
        bool ok = true;
        for(int j = 0; j < n; ++j){
            if(s[x] != s[y]){
                ok = false;
                break;
            }
            x >>= 1;
            y >>= 1;
        }
        if(ok) f[i]++;
    }
    long long ans = 0;
    for(int i = 0; i < (1 << n); ++i)
        ans += 1LL * f[i] * f[(1 << n) - 1 - i];
    printf("%lld\n", ans);
    return 0;
}
