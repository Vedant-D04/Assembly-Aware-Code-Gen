#include <cstdio>
int n,m,a[30][30],ans=30;
main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)
		for(int j=0;j<scanf("%*d");j++)
			scanf("%d",a[i]+j),ans&=~(1<<(a[i][j]-1));
	printf("%d\n",30-__builtin_popcount(ans));
}
