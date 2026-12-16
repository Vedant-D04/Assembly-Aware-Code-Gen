#include<stdio.h>
int main(){
	int n,x;
	scanf("%d%d",&n,&x);
	int a[n];
	for(int i=0;i<n;i++)
		scanf("%d",&a[i]);
	int s=0;
	for(int i=0;i<n;i++)
		s+=a[i];
	x-=s;
	int min=a[0];
	for(int i=1;i<n;i++){
		if(min>a[i])
			min=a[i];
	}
	int ans=n+x/min;
	printf("%d",ans);
	return 0;
}
