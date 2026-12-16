#include<cstdio>
int a[200005],n;
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=n;i>=1;i--)printf("%d ",a[i]);
	return 0;
}
