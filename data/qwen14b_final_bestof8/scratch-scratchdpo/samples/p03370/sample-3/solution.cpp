#include <cstdio>
using namespace std;
int n,x,ans,tot,m[105];
int main(){
	scanf("%d%d",&n,&x);
	for(int i=1;i<=n;i++){
		scanf("%d",&m[i]);
		tot+=m[i];
	}
	x-=tot;
	ans=n;
	for(int i=1;i<=n;i++)
		ans+=(x/m[i]);
	printf("%d\n",ans);
	return 0;
}
