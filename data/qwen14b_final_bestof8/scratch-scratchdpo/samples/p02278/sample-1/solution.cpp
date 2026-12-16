#include <stdio.h>
int main(){
	int a[1005],n,t;
	long long ans=0;
	scanf("%d",&n);
	for(int i=0;i<n;i++) scanf("%d",a+i);
	for(int i=0;i<n;i++){
		t=i;
		for(int j=i+1;j<n;j++)
			if(a[j]<a[t]) t=j;
		ans+=a[t];
		a[t]=a[i];
	}
	printf("%lld\n",ans);
	return 0;
}
