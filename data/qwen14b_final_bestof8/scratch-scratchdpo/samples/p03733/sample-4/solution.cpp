#include<cstdio>
int n,t;
long long ans=0,last=0;
main(){
scanf("%d%d",&n,&t);
while(n--)scanf("%lld",&ans),ans=max(ans,last+=t);
printf("%lld",ans);
}
