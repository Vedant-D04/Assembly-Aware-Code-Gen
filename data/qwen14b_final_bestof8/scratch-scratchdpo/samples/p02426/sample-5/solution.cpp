#include<cstdio>
#include<algorithm>
#define reg register int
using namespace std;
int T,n,m,a[10],c[64];
int main()
{
	scanf("%d%d",&T,&n);
	for(reg i=0;i<n;++i)
	{
		int k;
		scanf("%d",&k);
		while(k--)
		{
			int x;
			scanf("%d",&x);
			a[i]|=(1LL<<x);
		}
	}
	while(T--)
	{
		int op,p;
		scanf("%d%d",&op,&p);
		if(op==0)
		{
			if(a[p]&1)
				puts("1");
			else
				puts("0");
		}
		else if(op==1)
			a[0]|=a[p];
		else if(op==2)
			a[0]&=~a[p];
		else if(op==3)
			a[0]^=a[p];
		else if(op==4)
		{
			if((a[0]&a[p])==a[p])
				puts("1");
			else
				puts("0");
		}
		else if(op==5)
		{
			if(a[0]&a[p])
				puts("1");
			else
				puts("0");
		}
		else if(op==6)
		{
			if((a[0]&a[p])==0)
				puts("1");
			else
				puts("0");
		}
		else if(op==7)
		{
			printf("%d\n",__builtin_popcountll(a[0]&a[p]));
		}
		else
		{
			printf("%lld\n",a[0]&a[p]);
		}
	}
	return 0;
}
