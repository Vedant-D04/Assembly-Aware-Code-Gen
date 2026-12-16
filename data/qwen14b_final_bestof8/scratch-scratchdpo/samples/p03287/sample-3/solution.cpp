#include <cstdio>
using namespace std;

int main(){
	int n,m;
	long long a[100005];
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)
		scanf("%lld",&a[i]);
	a[0]%=m;
	for(int i=1;i<n;i++)
		a[i]=(a[i-1]+a[i])%m;
	long long ans=0;
	int c[100005]={0};
	c[0]=1;
	for(int i=0;i<n;i++){
		ans+=c[a[i]];
		c[a[i]]++;
	}
	printf("%lld\n",ans);
	return 0;
}
