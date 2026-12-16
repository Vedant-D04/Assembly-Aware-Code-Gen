#include<cstdio>
#include<cstring>
int n,m,a[200002],b[200002],pos[200002];
int main()
{
	int i,j,x;
	scanf("%d%d",&n,&m);
	for(i=1;i<=n;++i)a[i]=b[i]=i,pos[i]=i;
	while(m--)
	{
		scanf("%d",&x);
		if(pos[x]!=1)
		{
			for(j=pos[x];j>1;--j)b[j]=b[j-1],pos[b[j]]=j;
			b[1]=x;pos[x]=1;
		}
	}
	for(i=1;i<=n;++i)printf("%d\n",b[i]);
	return 0;
}
