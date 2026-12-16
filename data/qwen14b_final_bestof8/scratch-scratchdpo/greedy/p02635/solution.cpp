#include<cstdio>
using namespace std;
int n,m,a[305],b[305],c[305];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%1d",&a[i]);
	b[0]=1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<i;j++){
			c[j]=b[j];
			if(a[i]==1)c[j+1]=(c[j+1]+b[j])%998244353;
		}
		for(int j=0;j<=i;j++)b[j]=c[j];
	}
	int ans=0;
	for(int i=0;i<=n;i++)ans=(ans+b[i])%998244353;
	printf("%d\n",ans);
	return 0;
}
