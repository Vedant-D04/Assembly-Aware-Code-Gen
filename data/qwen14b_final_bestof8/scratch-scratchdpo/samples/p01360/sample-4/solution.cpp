#include<stdio.h>
int n,m;
char s[100005];
int main()
{
	while(1)
	{
		scanf("%s",s);
		if(s[0]=='#')return 0;
		n=0; m=0;
		for(int i=0; s[i]!='\0'; i++)
			if(s[i]!=s[i+1])n++;
			else m++;
		printf("%d\n",m-(n%2));
	}
}
