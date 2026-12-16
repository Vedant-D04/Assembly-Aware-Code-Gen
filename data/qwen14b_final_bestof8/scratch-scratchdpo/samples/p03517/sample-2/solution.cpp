#include<cstdio>
#include<cstring>
#define INF 0x3f3f3f3f
using namespace std;
int n,m,k,c[100005],fa[100005];
struct node{
	int a,b,w;
}e[100005];
int find(int x)
{
	if(x!=fa[x])fa[x]=find(fa[x]);
	return fa[x];
}
int main()
{
	scanf("%d%d%d",&n,&m,&k);
	for(int i=1;i<=n;i++)
	{
		scanf("%d",&c[i]);
		fa[i]=c[i];
	}
	for(int i=1;i<=m;i++)
		scanf("%d%d%d",&e[i].a,&e[i].b,&e[i].w);
	int cnt=0,sum=0;
	for(int i=1;i<=m;i++)
	{
		int x=find(e[i].a),y=find(e[i].b);
		if(x!=y)
		{
			fa[x]=y;
			sum+=e[i].w;
			cnt++;
		}
	}
	if(cnt<k)printf("-1\n");
	else printf("%d\n",sum);
	return 0;
}
