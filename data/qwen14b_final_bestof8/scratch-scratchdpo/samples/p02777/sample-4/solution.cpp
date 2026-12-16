#include<stdio.h>
int main()
{
	char s[12],t[12],u[12];
	int a,b;
	scanf("%s%s",s,t);
	scanf("%d%d",&a,&b);
	scanf("%s",u);
	if(strcmp(s,u)==0)
		a--;
	else if(strcmp(t,u)==0)
		b--;
	printf("%d %d",a,b);
}
