#include<stdio.h>
char s[4];
int main(){
	scanf("%s",s);
	int len=0;
	while(s[len]!='\0')len++;
	if(len==2)printf("%s\n",s);
	else printf("%c%c%c\n",s[2],s[1],s[0]);
	return 0;
}
