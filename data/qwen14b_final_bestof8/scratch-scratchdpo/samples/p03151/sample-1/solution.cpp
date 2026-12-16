#include<stdio.h>
int main(){
	int n;
	scanf("%d",&n);
	long long a[n],b[n];
	long long sum=0;
	int ans=0;
	for(int i=0;i<n;i++){
		scanf("%lld",&a[i]);
		sum+=a[i];
	}
	for(int i=0;i<n;i++){
		scanf("%lld",&b[i]);
		if(a[i]<b[i]){
			ans+=(b[i]-a[i]);
		}
		sum-=b[i];
	}
	if(sum<0){
		printf("-1\n");
	}else{
		printf("%d\n",ans);
	}
	return 0;
}
