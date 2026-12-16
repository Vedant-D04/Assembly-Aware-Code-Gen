#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int MAXN=100005;
int n,m,L[MAXN],R[MAXN],D[MAXN];
ll x[MAXN];
bool vis[MAXN];
int fa[MAXN];
int find(int x){
	return fa[x]==x?x:fa[x]=find(fa[x]);
}
void merge(int x,int y){
	int fx=find(x),fy=find(y);
	if(fx!=fy){
		fa[fx]=fy;
		x-=y;
		ll tmp=x-(x-fx+fy)%n;
		if(tmp%x==0&&tmp/x>=-1&&tmp/x<=1){
			for(int i=1;i<=n;i++) if(find(i)==fx) x[i]+=tmp;
		}
	}
}
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) fa[i]=i,x[i]=0;
	for(int i=1;i<=m;i++) scanf("%d%d%d",&L[i],&R[i],&D[i]);
	for(int i=1;i<=m;i++){
		int l=L[i],r=R[i],d=D[i];
		if(vis[l]||vis[r]){
			ll tmp=x[r]-x[l];
			if(tmp!=d){
				printf("No\n");
				return 0;
			}
		}
		else{
			merge(r,l+d);
		}
		vis[l]=vis[r]=1;
	}
	printf("Yes\n");
	return 0;
}
