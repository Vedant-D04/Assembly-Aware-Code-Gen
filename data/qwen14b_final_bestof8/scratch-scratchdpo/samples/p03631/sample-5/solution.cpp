#include<cstdio>
int n,a,b,c;
int main()
{
	scanf("%d",&n);
	a=n/100;
	b=n/10%10;
	c=n%10;
	if(a==c) printf("Yes");
	else printf("No");
	return 0;
}
