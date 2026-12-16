#include<cstdio>
using namespace std;
typedef long long ll;
ll n,a,b,s[100005],f[100005];
int main(){
	scanf("%lld%lld%lld",&n,&a,&b);
	for(int i=1;i<=n;i++)scanf("%lld",&s[i]);
	f[0]=1;
	for(int i=1;i<=n;i++){
		f[i]=f[i-1];
		if(s[i]-s[1]>=a)f[i]=(f[i]+f[i-1])%1000000007;
		if(i>1&&s[i]-s[i-1]>=b)f[i]=(f[i]+f[i-2])%1000000007;
	}
	printf("%lld\n",f[n]);
	return 0;
}
