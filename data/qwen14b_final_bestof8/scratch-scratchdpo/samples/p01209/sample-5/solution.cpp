#include<cstdio>
#include<cstring>
int a[13],n,m;
char s[14];
void change()
{
	int i,j;
	m=0;
	for(i=0;i<strlen(s);i++)
		if(s[i]>='A')a[i]=s[i]-'A'+10;
		else a[i]=s[i]-'0';
	while(1)
	{
		j=0;
		for(i=0;i<strlen(s);i++)j=j*n+a[i];
		m=j;
		if(j>=n)
		{
			for(i=0;i<strlen(s);i++)
			{
				a[i]=j%n;
				j=j/n;
			}
		}
		else break;
	}
}
int main()
{
	while(scanf("%d %s",&n,s),n||m)
	{
		change();
		int ans=0,i;
		for(i=0;i<32;i++)
			ans+=(m/(n-1-i));
		printf("%d\n",ans);
	}
	return 0;
}
