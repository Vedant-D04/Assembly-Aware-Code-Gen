#include<cstdio>
using namespace std;
int n,m,a[305],b[305],c[305];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)b[i]=b[i-1]+(a[i]==0),c[i]=c[i-1]+(a[i]==1);
	for(int i=1;i<=n;i++){
		int x=b[i],y=n-b[i]-c[i];
		if(x>y)printf("0"),exit(0);
	}
	if(m>=n)return printf("0"),0;
	long long ans=1;
	for(int i=1;i<=n;i++){
		int x=b[i],y=c[i];
		if(!x)ans*=y+1;
		else ans*=(y+x)/x;
		ans%=998244353;
	}
	printf("%lld",ans);
	return 0;
}
