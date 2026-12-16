#include <stdio.h>
#include <algorithm>

long long ans;
int n, a[100000], b[100000], c[100000];

int main(){
    scanf("%d", &n);
    for(int i = 0; i < n; ++i) scanf("%d", &a[i]);
    for(int i = 0; i < n; ++i) scanf("%d", &b[i]);
    for(int i = 0; i < n; ++i) scanf("%d", &c[i]);
    std::sort(a, a+n);
    std::sort(b, b+n);
    std::sort(c, c+n);
    int ia = 0, ib = 0, ic = 0;
    while(ia < n && ib < n && ic < n){
        if(b[ib] > a[ia]){
            while(ic < n && c[ic] <= b[ib]) ++ic;
            if(ic < n) ans += n - ic;
            else break;
        }else ++ia;
    }
    printf("%lld\n", ans);
    return 0;
}
