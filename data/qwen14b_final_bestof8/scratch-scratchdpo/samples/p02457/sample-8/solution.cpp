#include<cstdio>
#include<cstring>
using namespace std;
int n,m,a,b,tot,ans,key[200005],tot2;
char ch[10];
int main()
{
	scanf("%d",&n);
	while(n--)
	{
		scanf("%s",ch);
		if(ch[0]=='0')
		{
			scanf("%d",&a);
			tot++;
			key[tot]=a;
			for(a=tot;a>1&&key[a]<key[a-1];a--)
				swap(key[a],key[a-1]);
			printf("%d\n",tot);
		}
		else if(ch[0]=='1')
		{
			scanf("%d",&a);
			ans=0;
			for(int i=1;i<=tot;i++)
				if(key[i]==a)
				{
					ans=1;
					break;
				}
			printf("%d\n",ans);
		}
		else if(ch[0]=='2')
		{
			scanf("%d",&a);
			tot2=0;
			for(int i=1;i<=tot;i++)
				if(key[i]!=a)
					key[++tot2]=key[i];
			tot=tot2;
		}
		else if(ch[0]=='3')
		{
			scanf("%d%d",&a,&b);
			for(int i=1;i<=tot;i++)
				if(key[i]>=a&&key[i]<=b)
					printf("%d\n",key[i]);
		}
	}
	return 0;
}
