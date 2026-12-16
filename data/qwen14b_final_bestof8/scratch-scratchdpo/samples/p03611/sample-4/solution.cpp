#include <cstdio>
int a[100001],n,mx;
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
        mx = mx > a[i] ? mx : a[i];
    }
    int ans = 0;
    for(int x=mx-1;x<=mx+1;x++){
        int cnt = 0;
        for(int i=1;i<=n;i++){
            if(a[i]+1==x||a[i]-1==x||a[i]==x)cnt++;
        }
        ans = ans > cnt ? ans : cnt;
    }
    printf("%d",ans);
}
