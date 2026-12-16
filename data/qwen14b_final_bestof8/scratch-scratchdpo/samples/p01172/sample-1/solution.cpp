#include<cstdio>
#include<algorithm>

int main()
{
	int x,y;
	while(scanf("%d%d",&x,&y)!=EOF)
	{
		if(x==0&&y==0)break;
		int r=x*10;
		bool flag=0;
		int f[999999];
		int len=0;
		int t=0;
		memset(f,-1,sizeof(f));
		while(r!=0)
		{
			if(flag==0)
			{
				if(r<y)
				{
					len++;
					r=r*10;
				}
				else flag=1;
			}
			else
			{
				if(f[r]!=-1)
				{
					t=f[r];
					break;
				}
				else
				{
					f[r]=len;
					r=r%y;
					r=r*10;
					len++;
				}
			}
		}
		printf("%d %d\n",t,len-t);
	}
	return 0;
}
