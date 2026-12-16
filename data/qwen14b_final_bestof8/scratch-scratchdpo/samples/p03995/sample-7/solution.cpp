#include <cstdio>
#include <cstring>
#define N 100010
int n,m,a,b,c,ans,tag;
int s[2][N];
bool f[N],h[N];
int main()
{
	scanf("%d%d",&m,&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d%d%d",&a,&b,&c);
		s[a&1][b&1]+=c;
		if(a+b&1) f[i]=1;
		else h[i]=1;
	}
	for(int i=1;i<=n;++i)
	{
		if(f[i])
		{
			if(ans==0) ans=s[0][0]-s[1][1];
			else if(ans!=s[0][0]-s[1][1])
			{
				tag=1; break;
			}
		}
		if(h[i])
		{
			if(ans==0) ans=s[0][1]-s[1][0];
			else if(ans!=s[0][1]-s[1][0])
			{
				tag=1; break;
			}
		}
	}
	if(tag==1) printf("No");
	else printf("Yes");
	return 0;
}
