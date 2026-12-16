#include<cstdio>
int n,e,t,x[100005],ans;
int main(){
	scanf("%d%d%d",&n,&e,&t);
	for(int i=1;i<=n;i++)scanf("%d",&x[i]);
	for(int i=1;i<=n;i++){
		ans+=t;
		if(i<n)ans+=x[i+1]-x[i];
	}
	ans+=e-x[n];
	printf("%d",ans);
	return 0;
}
