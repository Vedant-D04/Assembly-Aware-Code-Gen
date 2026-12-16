#include<stdio.h>
#include<string.h>
int main()
{
	char s[4];
	scanf("%s",s);
	int len=strlen(s);
	if(len==2)
		printf("%s",s);
	else
	{
		for(int i=len-1;i>=0;i--)
			printf("%c",s[i]);
	}
	return 0;
}
