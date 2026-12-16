#include<cstdio>
int main()
{
	int x,y;
	while(scanf("%d%d",&x,&y)!=EOF)
	{
		if(x==0&&y==0)break;
		x*=10;
		int ans=0,flag=0;
		for(int i=0;i<20;i++)
		{
			if(x<y)
			{
				x*=10;
				ans++;
			}
			else if(x%y==0)
			{
				flag=1;
				break;
			}
			else
			{
				int t=x/y;
				x=x%y;
				x*=10;
			}
		}
		if(flag)printf("%d %d\n",ans,0);
		else printf("%d %d\n",ans-1,1);
	}
	return 0;
}
