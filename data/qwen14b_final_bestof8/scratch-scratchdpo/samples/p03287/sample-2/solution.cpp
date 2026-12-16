#include<stdio.h>
int main(){
    long long n,m,s=0,a[100005],c[1000000005]={0},p=0;
    scanf("%lld%lld",&n,&m);
    c[0]=1;
    for(int i=1;i<=n;i++){
        scanf("%lld",&a[i]);
        s=(s+a[i])%m;
        p+=c[s];
        c[s]++;
    }
    printf("%lld",p);
}
