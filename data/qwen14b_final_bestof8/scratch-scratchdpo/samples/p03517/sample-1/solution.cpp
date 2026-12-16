#include<cstdio>
int n,m,k,fa[100010],x,y,cnt;
long long ans=0;
struct edge{int x,y,w;}e[200010];
inline int find(int x){return fa[x]?fa[x]=find(fa[x]):x;}
inline void merge(int x,int y)
{
	x=find(x),y=find(y);
	if(x==y)return;
	fa[x]=y,--cnt;
}
int main()
{
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;++i)scanf("%d",&e[i].w);
	for(int i=1;i<=m;++i)scanf("%d%d%d",&e[i].x,&e[i].y,&e[i].w);
	cnt=k;
	for(int i=n+1;i<=n+m;++i)
	{
		e[i].w=e[e[i].x].w;
		e[i].x=e[i].y;
		e[i].y=e[e[i].x].w;
	}
	for(int i=1;i<=n+m;++i)
	{
		x=find(e[i].x),y=find(e[i].y);
		if(x!=y)
		{
			merge(x,y);
			ans+=e[i].w;
		}
	}
	printf(cnt==1?("%lld\n"):("-1\n"),ans);
	return 0;
}
