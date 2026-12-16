#include <cstdio>
int n,p,ans=1000000;
main(){
	scanf("%d",&n);
	while(n--)scanf("%d",&p),ans-=p;
	n=0;scanf("%d",&p);ans+=p/2;
	while(n++<2)scanf("%d",&p),ans+=p;
	printf("%d",ans);
}
