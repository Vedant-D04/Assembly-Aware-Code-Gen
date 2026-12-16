#include <cstdio>
using namespace std;

typedef long long LL;
const int mod = 1e9+7;

LL n,a,b;
int x[100005],y[100005];

int main(){
	scanf("%lld %lld %lld",&n,&a,&b);
	for (int i=1;i<=n;i++) scanf("%d",&x[i]);
	int ans=0;
	y[0]=1;
	for (int i=1;i<=n;i++){
		y[i]=(y[i-1]*2)%mod;
		if (x[i]-x[i-1]<a) y[i]=y[i-1];
		if (i>=2&&x[i]-x[i-2]<b) y[i]=(y[i]-y[i-2]+mod)%mod;
	}
	printf("%d\n",y[n]);
	return 0;
}
