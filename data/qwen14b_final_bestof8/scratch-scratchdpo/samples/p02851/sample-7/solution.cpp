#include<cstdio>
#define ll long long
ll n,m,a[200005],s=0,t=0,ans=0;
int main(){
	scanf("%lld%lld",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%lld",&a[i]);
		s=(s+a[i])%m;
		t++;
		if(s==t) ans++;
		ans+=t-1-s%m+((s+m)%m==t);
	}
	printf("%lld",ans);
	return 0;
}
