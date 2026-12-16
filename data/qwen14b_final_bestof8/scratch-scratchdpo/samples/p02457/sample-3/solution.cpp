#include <cstdio>
const int N=200010;
int n,m,a[N<<1],tr[N<<2];
void add(int x,int c)
{
	int i=x+N;
	tr[i]+=c;
	for(i>>=1;i;i>>=1)tr[i]=tr[i<<1]+tr[i<<1|1];
}
int sum(int x,int y)
{
	int res=0;
	x+=N;y+=N;
	for(;x<=y;x>>=1,y>>=1)
	{
		if(x&1)res+=tr[x++];
		if(~y&1)res+=tr[y--];
	}
	return res;
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		char op[10];
		int x,y;
		scanf("%s",op);
		if(op[0]=='0')
		{
			scanf("%d",&x);
			add(x,1);printf("%d\n",sum(0,x));
		}
		else if(op[0]=='1')
		{
			scanf("%d",&x);
			printf("%d\n",sum(x,x));
		}
		else if(op[0]=='2')
		{
			scanf("%d",&x);
			add(x,-1);
		}
		else
		{
			scanf("%d%d",&x,&y);
			for(int j=sum(0,x-1);j<sum(0,y);j++)
			{
				for(int k=x;k<=y;k++)
					if(sum(0,k)-sum(0,k-1))
					{
						printf("%d\n",k);break;
					}
			}
		}
	}
	return 0;
}
