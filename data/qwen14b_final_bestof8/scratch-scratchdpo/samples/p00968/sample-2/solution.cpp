#include<cstdio>
#include<cstring>
#include<algorithm>
#define MAXN 10000
using namespace std;
char s[MAXN];
bool c1,c2;
int n;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		c1=false;c2=false;
		while(scanf("%c",&s[i])==1)
			if(s[i]=='\n')
				break;
	}
	n++;
	for(int i=1;i<n;i++)
	{
		int len=strlen(s+i);
		for(int j=0;j<len;j++)
			if(s[i+j]>='0'&&s[i+j]<='9')
			{
				c1=true;
				for(int k=j;k<len;k++)
					if(!(s[i+k]>='0'&&s[i+k]<='9'))
					{
						j=k-1;
						break;
					}
			}
			else if((s[i+j]>='A'&&s[i+j]<='Z')||(s[i+j]>='a'&&s[i+j]<='z'))
			{
				c2=true;
				for(int k=j;k<len;k++)
					if((!(s[i+k]>='A'&&s[i+k]<='Z'))&&(!(s[i+k]>='a'&&s[i+k]<='z')))
					{
						j=k-1;
						break;
					}
			}
		if(c1&&!c2)
			printf("+\n");
		else if(!c1&&c2)
			printf("-\n");
		else
		{
			for(int j=0;j<len;j++)
				if(s[i+j]!=s[j])
				{
					if(s[i+j]<s[j])
						printf("-\n");
					else
						printf("+\n");
					break;
				}
				else if(j==len-1)
					printf("+\n");
		}
	}
	return 0;
}
