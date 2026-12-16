#include <cstdio>
using namespace std;
long long mod = 1000000007;
int n,a,b;
long long s[100000];
long long f[100000];
int main(){
	scanf("%d%d%d",&n,&a,&b);
	for(int i=1;i<=n;i++)scanf("%lld",&s[i]);
	f[0]=1;
	for(int i=1;i<=n;i++){
		f[i]=f[i-1]*2%mod;
		if(i>=2&&s[i]-s[i-1]>=a)f[i]=(f[i]-f[i-2]+mod)%mod;
		if(i>=3&&s[i]-s[i-2]>=b)f[i]=(f[i]-f[i-3]+mod)%mod;
	}
	printf("%lld\n",f[n]);
	return 0;
}
