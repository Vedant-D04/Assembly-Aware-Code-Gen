#include<cstdio>
#define maxn 100005
using namespace std;
int p[maxn],a[maxn],n,m,ans,mod=1000000007;
inline int find(int x){
	if(p[x]!=x)p[x]=find(p[x]);
	return p[x];
}
int main(){
	while(scanf("%d%d",&n,&m)!=EOF&&n+m){
		for(register int i=1;i<=n;++i)a[i]=p[i]=i;
		while(m--){
			int x,y;
			scanf("%d%d",&x,&y);
			x=find(x),y=find(y);
			if(x!=y)a[x]=y;
		}
		ans=1;
		for(register int i=1;i<=n;++i)if(a[i]==i)ans=(ans*2)%mod;
		printf("%d\n",ans);
	}
}
