#include<cstdio>
#include<cstring>
char s[105],t[10000005];
int main()
{
	int i,j,k,l,n;
	while(scanf("%s%d",s,&n)!=EOF)
	{
		if(n==0&&s[0]==48)break;
		k=0;j=0;l=0;
		while(s[k]!=0)
		{
			if(s[k]>='0'&&s[k]<='9')
			{
				i=s[k]-48;k++;
				while(s[k]>='0'&&s[k]<='9')
				{
					i=i*10+s[k]-48;k++;
				}
				while(i--)
				{
					for(j=l-1;j>=0;j--)
					{
						t[k]=t[j];
						k++;
					}
				}
			}
			else if(s[k]=='(')
			{
				l=k;k++;
			}
			else if(s[k]==')')
			{
				k++;
			}
			else
			{
				t[k]=s[k];
				k++;
			}
		}
		if(k<=n)printf("0\n");
		else printf("%c\n",t[n]);
	}
	return 0;
}
