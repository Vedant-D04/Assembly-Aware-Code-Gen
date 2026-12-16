#include<cstdio>
#define N 100000+10
#define LL long long
using namespace std;
LL n,c,k,t[N],ans,l,r,mid;
int main(){
	scanf("%lld%lld%lld",&n,&c,&k);
	for(int i=1;i<=n;i++)scanf("%lld",&t[i]);
	for(int i=1;i<=n;i++)t[i]+=k;
	sort(t+1,t+n+1);
	l=1,r=n;ans=0;
	while(l<=r){
		mid=(l+r)/2;
		LL last=0,now=0,num=1;
		for(int i=1;i<=n;i++){
			if(t[i]-last>k)num++,last=t[i-1],now=1;
			else now++;
			if(now>c)num++,last=t[i],now=1;
		}
		if(num<=mid)r=mid-1,ans=mid;
		else l=mid+1;
	}
	printf("%lld",ans);
	return 0;
}
