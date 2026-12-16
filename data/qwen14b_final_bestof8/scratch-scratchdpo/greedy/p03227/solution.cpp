#include<cstdio>
char s[4];
int main(){
	scanf("%s",s);
	int len=0;
	while(s[len])len++;
	if(len==2)printf("%s",s);
	else printf("%c%c%c",s[2],s[1],s[0]);
	return 0;
}
