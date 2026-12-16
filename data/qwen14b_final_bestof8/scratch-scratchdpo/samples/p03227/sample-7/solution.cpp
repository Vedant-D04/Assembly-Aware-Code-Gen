#include <cstdio>
char s[4];
int main(){
	scanf("%s",s);
	if(s[2])printf("%c%c%c\n",s[2],s[1],s[0]);
	else printf("%s\n",s);
	return 0;
}
