#include<cstdio>
using namespace std;
const int N=1e5+10;
int n,m,a[N],fa[N];
inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)scanf("%d",a+i),fa[i]=i;
	for(int i=1,x,y;i<=m;i++){
		scanf("%d%d",&x,&y);
		fa[find(x)]=find(y);
	}
	int cnt=0;long long ans=0;
	for(int i=0;i<n;i++)if(fa[i]==i){
		cnt++;
		ans+=a[i];
	}
	if(cnt==1)printf("%lld\n",ans-1);
	else printf("Impossible\n");
	return 0;
}
