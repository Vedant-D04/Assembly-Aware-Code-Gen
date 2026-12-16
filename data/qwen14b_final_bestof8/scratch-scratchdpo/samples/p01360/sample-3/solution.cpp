#include<cstdio>
int main()
{
	int t=0;
	char s[100010];
	while(scanf("%s",s),s[0]!='#')
	{
		int n=strlen(s);
		int l=0,r=0;
		int ans=0;
		for(int i=0;i<n;i++)
			if((s[i]-'1')%2==0)
			{
				ans+=l==r;
				r=i+1;
			}
			else
			{
				ans+=l==r;
				l=i+1;
			}
		printf("%d\n",ans);
	}
	return 0;
}
