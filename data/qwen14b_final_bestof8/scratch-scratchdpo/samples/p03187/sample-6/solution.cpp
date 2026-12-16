#include<cstdio>
#define ll long long
using namespace std;
ll n,l,d,r,ans,now;
int main(){
	scanf("%lld%lld",&l,&n);
	for(int i=1;i<=n;i++){
		scanf("%lld",&d);
		ans+=d-now;
		now=d;
	}
	if(now!=l)ans+=(l-now);
	else ans+=(l-d);
	while(n--){
		scanf("%lld",&r);
		d=r;
		if(d>now){
			ans+=(d-now);
		}
		else{
			ans+=(l-now+d);
		}
		now=d;
	}
	printf("%lld",ans);
	return 0;
}
