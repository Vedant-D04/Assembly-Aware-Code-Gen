#include<cstdio>
#include<algorithm>
using namespace std;
int main(){
	int n;long long e,t,x[100005];
	scanf("%d%lld%lld",&n,&e,&t);
	for(int i=1;i<=n;i++){
		scanf("%lld",&x[i]);
	}
	long long ans=e;
	for(int i=1;i<=n;i++){
		ans+=max(0LL,(t-(x[i]-x[i-1]))/t)*t+x[i]-x[i-1];
	}
	printf("%lld",ans);
}
