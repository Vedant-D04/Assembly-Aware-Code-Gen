#include <cstdio>
int main(){
	int n,a[1000];
	scanf("%d",&n);
	for(int i=0;i<n;i++)scanf("%d",a+i);
	int ans=0;
	for(int i=n;i>1;i--){
		int t=a[0],pos=0;
		for(int j=1;j<i;j++)
			if(a[j]<t)t=a[j],pos=j;
		ans+=t+a[pos];
		a[pos]=a[i-1];
	}
	printf("%d\n",ans);
	return 0;
}
