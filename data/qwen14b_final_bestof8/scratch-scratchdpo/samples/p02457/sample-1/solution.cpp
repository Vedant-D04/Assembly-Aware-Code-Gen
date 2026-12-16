#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;

const int MAXN = 200010;
const int MAXM = 1000010;

int n,m,Q,a[MAXN],b[MAXN],c[MAXN],p[MAXN],q[MAXN],r[MAXN];
int cnt,tot,ans;

inline void update(int x,int v)
{
	for (int i=x;i<=n;i+=i&-i) p[i]+=v;
}

inline int query(int x)
{
	int ret=0;
	for (int i=x;i>0;i-=i&-i) ret+=p[i];
	return ret;
}

int main()
{
	scanf("%d",&Q);
	for (int i=1;i<=Q;i++)
	{
		int op,x,y;
		scanf("%d%d",&op,&x);
		if (op==0)
		{
			if (!query(x))
			{
				update(x,1);
				printf("%d\n",query(MAXM));
			}
			else printf("%d\n",query(MAXM));
		}
		else if (op==1)
		{
			printf("%d\n",query(x));
		}
		else if (op==2)
		{
			if (query(x)) update(x,-1);
		}
		else
		{
			y=x;
			scanf("%d",&x);
			for (int j=x;j<=y;j++) if (query(j)) printf("%d\n",j);
		}
	}
	return 0;
}
