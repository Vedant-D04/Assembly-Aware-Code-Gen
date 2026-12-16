#include<cstdio>
#include<cstring>
char s[105];
int n,i,j,k,l,m,t;
int main()
{
	while(scanf("%s%d",s,&n)!=EOF)
	{
		if(!strcmp(s,"0"))break;
		i=0;j=0;k=0;l=0;m=0;t=0;
		while(s[i])
		{
			if(s[i]>='0'&&s[i]<='9')
			{
				j=j*10+s[i]-'0';
				i++;
			}
			else if(s[i]=='(')
			{
				k++;
				i++;
			}
			else if(s[i]==')')
			{
				k--;
				i++;
			}
			else if(k==0)
			{
				if(j==0)j=1;
				if(t+j-1>=n)
				{
					printf("%c\n",s[i]);
					t=0;j=0;i=0;
					break;
				}
				else
				{
					t+=j;
					j=0;
					i++;
				}
			}
			else
			{
				if(j==0)j=1;
				if(t+j-1>=n)
				{
					printf("%c\n",s[i]);
					t=0;j=0;i=0;
					break;
				}
				else
				{
					t+=j;
					j=0;
					i++;
				}
			}
		}
		if(i==0)printf("0\n");
	}
	return 0;
}
