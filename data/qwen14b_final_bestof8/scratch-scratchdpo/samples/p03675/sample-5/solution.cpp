#include<cstdio>
int a[200005],n;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i)scanf("%d",a+n-i);
	for(int i=1;i<=n;++i)printf("%d ",a[i]);
	return 0;
}
