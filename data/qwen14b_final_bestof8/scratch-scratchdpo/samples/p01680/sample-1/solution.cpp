#include <cstdio>
int T,n,m,a,b,fa[100005],f[100005],s[100005],ans;
__int64 p;
#define gc getchar()
#define pc putchar
inline int rd()
{
	int x=0,f=1,ch=gc;
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=gc;}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=gc;}
	return x*f;
}
inline void wr(int x)
{
	if(x==0){pc('0');return;}
	if(x<0){pc('-');wr(-x);return;}
	wr(x/10);
	pc(x%10+'0');
}
inline int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);}
int main()
{
	for(T=rd();T;T--)
	{
		n=rd();m=rd();
		for(a=1;a<=n;a++)fa[a]=a,s[a]=0;
		for(;m--;)
		{
			a=rd();b=rd();
			fa[find(a)]=find(b);
		}
		p=1;ans=0;
		for(a=1;a<=n;a++)if(fa[a]==a)ans++,p=(p<<1)%1000000007;
		wr((p+1000000007-ans)%1000000007);pc('\n');
	}
	return 0;
}
