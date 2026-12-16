#include <cstdio>
#define N 205
int mp[N][N], a[N][N], n, m, ans;
int main(){
    scanf("%d%d", &n, &m);
    for(int i=0;i<=9;++i)
        for(int j=0;j<=9;++j)
            scanf("%d", &mp[i][j]);
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j){
            scanf("%d", &a[i][j]);
            if(a[i][j]!=-1) ans+=mp[a[i][j]][1];
        }
    printf("%d\n", ans);
    return 0;
}
