#include<cstdio>
int n,m,d[100005],a,b,x;
main(){
	scanf("%d%d",&n,&m);
	for(;m--;){
		scanf("%d%d%d",&a,&b,&x);
		d[b]-=x,d[a]+=x;
	}
	for(a=1;a<=n;++a)
		if((d[a]+=d[a-1])<0){
			printf("No");
			return 0;
		}
	puts("Yes");
}
