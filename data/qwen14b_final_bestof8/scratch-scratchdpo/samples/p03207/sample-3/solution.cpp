#include<cstdio>
int p[11];
main(){
	int n,i,m=0;
	scanf("%d",&n);
	for(i=1;i<=n;i++)scanf("%d",&p[i]),m=(p[i]>p[m])?i:m;
	printf("%d",p[m]/2);
	for(i=1;i<=n;i++)if(i!=m)printf("+%d",p[i]);
}
