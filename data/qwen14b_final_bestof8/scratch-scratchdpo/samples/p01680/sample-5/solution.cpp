#include<cstdio>
#include<vector>
using namespace std;
const int maxn=100005,mod=1000000007;
vector<int> G[maxn];
int fa[maxn];
int find(int x){
	if(fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
int main(){
	int N,M,a,b;
	while(scanf("%d%d",&N,&M),N){
		for(int i=1;i<=N;i++)fa[i]=i,G[i].clear();
		for(int i=0;i<M;i++){
			scanf("%d%d",&a,&b);
			a=find(a);b=find(b);
			if(a!=b){
				G[a].push_back(b);
				fa[b]=a;
			}
		}
		int ans=1;
		for(int i=1;i<=N;i++)if(find(i)==i&&G[i].size()==0)ans=(ans*2)%mod;
		printf("%d\n",ans);
	}
	return 0;
}
