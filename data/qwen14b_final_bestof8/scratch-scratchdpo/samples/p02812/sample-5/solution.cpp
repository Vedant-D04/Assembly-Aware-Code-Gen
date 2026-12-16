#include<stdio.h>
int main()
{
	char s[51];
	int n,i,c=0;
	scanf("%d",&n);
	scanf("%s",s);
	for(i=0;i<n-2;i++)
	{
		if(s[i]=='A'&&s[i+1]=='B'&&s[i+2]=='C')
			c++;
	}
	printf("%d",c);
	return 0;
}
