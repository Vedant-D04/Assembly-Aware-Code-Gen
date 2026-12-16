#include<cstdio>
int n,m,i,j,flag,a[1005];
char s[1005],t[1005];
int main()
{
	scanf("%s%s",s,t);
	n=strlen(s);m=strlen(t);
	for(i=0;i<=n-m;i++)
	{
		flag=1;
		for(j=0;j<m;j++)
			if(s[i+j]!=t[j])
			{
				flag=0;
				break;
			}
		if(flag==1)
			a[++a[0]]=i;
	}
	for(i=1;i<=a[0];i++)
		printf("%d\n",a[i]);
	return 0;
}
