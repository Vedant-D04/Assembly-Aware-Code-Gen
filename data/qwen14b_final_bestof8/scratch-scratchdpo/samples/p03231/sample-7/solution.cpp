#include <stdio.h>
#define lli long long int
int main()
{
	lli n,m;
	scanf("%lld%lld",&n,&m);
	char s[n+1],t[m+1];
	scanf("%s",s);
	scanf("%s",t);
	lli l=1;
	lli flag=0;
	while(1)
	{
		if(l%n==0 && l%m==0)
		{
			int i=0,j=0;
			int temp=l/n;
			int f1=0,f2=0;
			for(i=0;i<n;i++)
				if(s[i]!=t[i*temp])
				{
					f1=1;
					break;
				}
			for(j=0;j<m;j++)
				if(t[j]!=s[j*temp])
				{
					f2=1;
					break;
				}
			if(f1==0 && f2==0)
			{
				flag=1;
				break;
			}
		}
		l++;
		if(l>100000000)
			break;
	}
	if(flag==1)
		printf("%lld\n",l-1);
	else
		printf("-1\n");
	return 0;
}
