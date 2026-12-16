#include<cstdio>
#define N 100010
int n,a[N];
main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	int ans=0;
	for(int i=1;i<=n;i++)if(a[i]==i)ans++;
	printf("%d\n",n-ans);
}
