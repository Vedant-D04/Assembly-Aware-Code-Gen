#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
#define MAXN 100005
int n,m,k,c[MAXN],p[MAXN],rank[MAXN];
struct edge{
	int u,v,w;
	bool operator<(const edge& a) const{
		return w<a.w;
	}
}e[MAXN];
bool check(int x){
	for(int i=1;i<=n;i++)p[i]=i,rank[i]=0;
	int cnt=0,sum=0;
	for(int i=1;i<=m;i++){
		if(c[e[i].u]&&c[e[i].v]){
			if(c[e[i].u]==c[e[i].v])continue;
			int fx=find(c[e[i].u]),fy=find(c[e[i].v]);
			if(fx!=fy){
				p[fx]=fy;
				sum+=e[i].w;
				cnt++;
			}
		}
		else if(!c[e[i].u]&&!c[e[i].v]){
			if(x==1){
				int fx=find(e[i].u),fy=find(e[i].v);
				if(fx!=fy){
					p[fx]=fy;
					sum+=e[i].w;
					cnt++;
				}
			}
		}
		else{
			int f=find(c[e[i].u]?c[e[i].u]:c[e[i].v]);
			int t=c[e[i].u]?e[i].u:e[i].v;
			if(find(t)!=f){
				p[find(t)]=f;
				sum+=e[i].w;
				cnt++;
			}
		}
	}
	for(int i=1;i<=k;i++){
		if(find(i)==i)cnt--;
	}
	return cnt==0;
}
int find(int x){
	if(p[x]!=x)p[x]=find(p[x]);
	return p[x];
}
int main(){
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;i++)scanf("%d",&c[i]);
	for(int i=1;i<=m;i++)scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].w);
	sort(e+1,e+m+1);
	if(!check(1)){
		printf("-1\n");
		return 0;
	}
	for(int i=1;i<=n;i++)p[i]=i,rank[i]=0;
	int cnt=0,sum=0;
	for(int i=1;i<=m;i++){
		if(c[e[i].u]&&c[e[i].v]){
			if(c[e[i].u]==c[e[i].v])continue;
			int fx=find(c[e[i].u]),fy=find(c[e[i].v]);
			if(fx!=fy){
				p[fx]=fy;
				sum+=e[i].w;
				cnt++;
			}
		}
		else if(!c[e[i].u]&&!c[e[i].v]){
			int fx=find(e[i].u),fy=find(e[i].v);
			if(fx!=fy){
				p[fx]=fy;
				sum+=e[i].w;
				cnt++;
			}
		}
		else{
			int f=find(c[e[i].u]?c[e[i].u]:c[e[i].v]);
			int t=c[e[i].u]?e[i].u:e[i].v;
			if(find(t)!=f){
				p[find(t)]=f;
				sum+=e[i].w;
				cnt++;
			}
		}
	}
	for(int i=1;i<=k;i++){
		if(find(i)==i)cnt--;
	}
	if(cnt==0)printf("%d\n",sum);
	else printf("-1\n");
	return 0;
}
