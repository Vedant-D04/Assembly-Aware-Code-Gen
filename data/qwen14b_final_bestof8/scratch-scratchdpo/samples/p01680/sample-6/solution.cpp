#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int mod=1000000007;
int n,m,a,b,cnt,fa[100005];
inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
	while(scanf("%d%d",&n,&m),n){
		for(int i=1;i<=n;++i)fa[i]=i;
		while(m--){
			scanf("%d%d",&a,&b);
			fa[find(a)]=find(b);
		}
		for(int i=1;i<=n;++i)if(find(i)==i)++cnt;
		printf("%lld\n",((ll)1<<cnt)%mod);
		cnt=0;
	}
	return 0;
}
