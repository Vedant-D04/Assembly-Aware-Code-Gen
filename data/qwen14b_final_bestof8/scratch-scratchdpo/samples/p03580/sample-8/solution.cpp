#include<stdio.h>
int main()
{
	int n,m=0;
	char s[500001];
	scanf("%d %s",&n,s);
	for(int i=1;i<n-1;i++)
		if(s[i]=='0'&&s[i-1]=='1'&&s[i+1]=='1')
			s[i]=s[i-1]=s[i+1]='0',m++;
	printf("%d",m);
	return 0;
}
