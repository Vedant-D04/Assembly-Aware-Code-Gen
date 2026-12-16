#include<cstdio>
int a,b,c,d;
int main()
{
	scanf("%d%d%d%d",&a,&b,&c,&d);
	if(a==b&&b==c||b==c&&c==d)
		printf("Yes");
	else
		printf("No");
	return 0;
}
