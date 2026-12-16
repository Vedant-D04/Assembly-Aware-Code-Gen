#include<cstdio>
#include<algorithm>
using namespace std;
int n,m;
long long ans=0,lst=0;
int main(){
	scanf("%d%d",&n,&m);
	while(n--){
		long long x;
		scanf("%lld",&x);
		ans+=min(x-lst,m);
		lst=x;
	}
	ans+=m;
	printf("%lld",ans);
	return 0;
}
