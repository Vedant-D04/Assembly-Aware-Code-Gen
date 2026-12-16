#include<stdio.h>
int main()
{
	char a[100005];
	int i,j,n;
	scanf("%s",a);
	n=strlen(a);
	if(n%2==0)
		printf("Second");
	else
		printf("First");
}
