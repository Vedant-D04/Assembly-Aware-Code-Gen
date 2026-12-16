#include<cstdio>
using namespace std;
int n,m,a,b,fa[100005],ans=1,mod=1000000007;
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
	while(scanf("%d%d",&n,&m),n){
		for(int i=1;i<=n;i++)fa[i]=i;
		while(m--){
			scanf("%d%d",&a,&b);
			fa[find(a)]=find(b);
		}
		for(int i=1;i<=n;i++)if(fa[i]==i)ans=(ans*2)%mod;
		printf("%d\n",ans);
		ans=1;
	}
	return 0;
}
