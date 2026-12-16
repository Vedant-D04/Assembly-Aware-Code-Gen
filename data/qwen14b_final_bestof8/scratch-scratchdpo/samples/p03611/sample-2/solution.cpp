#include<cstdio>
int n,a[100005];
int main(){
	int m=0;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
		m=(m>a[i])?m:a[i];
	}
	int b[m+2],ans=0;
	for(int i=0;i<=m+1;i++)b[i]=0;
	for(int i=0;i<n;i++){
		b[a[i]+1]++;
		b[a[i]]++;
		if(a[i]-1>=0)b[a[i]-1]++;
	}
	for(int i=0;i<=m+1;i++)
		ans=(ans>b[i])?ans:b[i];
	printf("%d",ans);
	return 0;
}
