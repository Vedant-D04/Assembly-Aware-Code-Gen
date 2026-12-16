#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=10010;
bool p[N];
int q[N],n=0;
void init()
{
	memset(p,0,sizeof(p));
	for(int i=2;i<N;i++)
	{
		if(!p[i]) q[n++]=i;
		for(int j=0;j<n&&q[j]*i<N;j++)
		{
			p[q[j]*i]=1;
			if(i%q[j]==0) break;
		}
	}
}
int main()
{
	int x;
	init();
	while(scanf("%d",&x)!=EOF)
	{
		if(x==0) break;
		int cnt=0;
		for(int i=0;i<n;i++)
		{
			int s=0;
			for(int j=i;j<n;j++)
			{
				s+=q[j];
				if(s==x)
				{
					cnt++;
					break;
				}
				else if(s>x)
					break;
			}
		}
		printf("%d\n",cnt);
	}
	return 0;
}
