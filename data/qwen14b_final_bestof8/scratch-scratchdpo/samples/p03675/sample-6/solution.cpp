#include<cstdio>
int main(){
	int n;
	scanf("%d",&n);
	int a[n];
	for(int i=0;i<n;i++)
		scanf("%d",a+i);
	int b[n];
	for(int i=0;i<n;i++)
		b[n-i-1]=a[i];
	for(int i=0;i<n;i++)
		printf("%d ",b[i]);
	return 0;
}
