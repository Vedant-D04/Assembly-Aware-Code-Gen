#include<cstdio>
#include<algorithm>
using namespace std;
const int maxn=1e5+10,mod=1e9+7;
int n,t,a[maxn],f[maxn];
int main(){
	scanf("%d%d",&n,&t);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	sort(a+1,a+n+1);
	f[0]=1;
	for(int i=1;i<=n;i++){
		f[i]=0;
		int l=max(0,i-t-1);
		for(int j=l;j<i;j++)
			if(a[j+1]-a[j]<=t)
				f[i]=(f[i]+f[j])%mod;
	}
	printf("%d\n",f[n]);
	return 0;
}
