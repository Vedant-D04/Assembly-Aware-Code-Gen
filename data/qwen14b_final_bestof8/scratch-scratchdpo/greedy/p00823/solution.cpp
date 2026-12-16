#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<algorithm>
using namespace std;
char s[100000];
int n,m,a,b,c,d,e,f,g,h,i,j,k,l,t,flag;
int w[100000];
char ch[100000];
int main()
{
	scanf("%s",s);
	while(strcmp(s,"END_OF_FIRST_PART")!=0)
	{
		scanf("%d",&w[t]);
		t++;
		scanf("%s",s);
	}
	while(1)
	{
		scanf("%s",s);
		if(strcmp(s,"0")==0) break;
		n=strlen(s);
		flag=0;
		for(i=0;i<n;i++)
		{
			if(s[i]=='(')
			{
				a=i;
				b=0;
				for(j=i+1;j<n;j++)
				{
					if(s[j]==')')
					{
						b=j;
						break;
					}
				}
				c=0;
				for(j=b+1;j<n;j++)
				{
					if(s[j]<'0'||s[j]>'9')
					{
						c=j;
						break;
					}
				}
				if(c==0) c=n;
				d=atoi(s+b+1);
				for(j=a+1;j<b;j++)
				{
					ch[j-a-1]=s[j];
				}
				ch[b-a-1]=0;
				for(j=0;j<d;j++)
				{
					for(k=0;k<b-a-1;k++)
					{
						s[i+k]=ch[k];
					}
					i+=b-a-1;
				}
				n-=b-a+c-b-1;
				i--;
			}
		}
		m=0;
		for(i=0;i<n;i++)
		{
			if(s[i]>='A'&&s[i]<='Z')
			{
				if(i+1<n&&s[i+1]>='a'&&s[i+1]<='z')
				{
					for(j=0;j<t;j++)
					{
						if(ch[j]==s[i]&&ch[j+1]==s[i+1])
						{
							m+=w[j];
							break;
						}
					}
					if(j==t)
					{
						flag=1;
						break;
					}
					i++;
				}
				else
				{
					for(j=0;j<t;j++)
					{
						if(ch[j]==s[i])
						{
							m+=w[j];
							break;
						}
					}
					if(j==t)
					{
						flag=1;
						break;
					}
				}
			}
		}
		if(flag==0) printf("%d\n",m);
		else printf("UNKNOWN\n");
	}
	return 0;
}
