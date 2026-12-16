#include<cstdio>
typedef long long ll;
int n,m,a,b,c,d;
ll f[100001];
int main(){
	scanf("%d%d%d",&n,&a,&b);
	ll ans=0;
	for(int i=1;i<=n;i++){
		scanf("%d",&c);
		d=a+b;
		if(c>=d) ans=(ans+f[i-1])%1000000007;
		f[i]=f[i-1];
		if(c<a) f[i]++;
		else if(c>=a&&c<b) f[i]=f[i-2];
	}
	printf("%lld\n",ans);
	return 0;
}
