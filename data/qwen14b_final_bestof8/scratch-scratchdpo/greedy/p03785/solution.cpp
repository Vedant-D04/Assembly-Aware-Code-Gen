#include<cstdio>
int n,c,k,t;
double ans;
int main(){
	scanf("%d%d%d",&n,&c,&k);
	while(n--){
		scanf("%d",&t);
		ans=(ans+t+k-1)/k*k;
		ans+=k;
	}
	printf("%.0f\n",ans/k);
	return 0;
}
