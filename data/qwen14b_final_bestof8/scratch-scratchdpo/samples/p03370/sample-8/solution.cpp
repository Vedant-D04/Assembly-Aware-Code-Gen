#include <stdio.h>
int main(){
	int n,x,m[100];
	scanf("%d%d",&n,&x);
	for(int i=0;i<n;++i)
		scanf("%d",&m[i]);
	int minm=m[0],sum=0;
	for(int i=0;i<n;++i){
		sum+=m[i];
		if(minm>m[i])
			minm=m[i];
	}
	x-=sum;
	int ans=n+x/minm;
	printf("%d\n",ans);
	return 0;
}
