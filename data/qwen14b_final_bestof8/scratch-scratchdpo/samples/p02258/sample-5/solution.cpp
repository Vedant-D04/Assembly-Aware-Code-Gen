#include <cstdio>
int main(){
    int n;
    scanf("%d",&n);
    long long ans=-1e18,x=1e18;
    for(int i=0;i<n;i++){
        long long t;
        scanf("%lld",&t);
        x=x<t?t:x;
        ans=ans>t-x?ans:t-x;
    }
    printf("%lld",ans);
}
