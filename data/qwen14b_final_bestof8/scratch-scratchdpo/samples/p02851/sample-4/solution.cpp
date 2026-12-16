#include<cstdio>
using namespace std;
typedef long long ll;
const int N=200005;
int n,k,a[N];
ll s[N],f[N],ans;
int main(){
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		s[i]=(s[i-1]+a[i])%k;
	}
	for(int i=1;i<=n;++i){
		int t=(s[i]-i+k)%k;
		ans+=f[t];
		f[t]++;
	}
	printf("%lld\n",ans);
	return 0;
}
