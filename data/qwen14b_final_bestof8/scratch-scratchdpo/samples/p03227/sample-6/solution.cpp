#include <cstdio>
char s[4];
int main(){
	scanf("%s",s);
	int len = strlen(s);
	if(len==2) printf("%s\n",s);
	else printf("%c%c%c\n",s[2],s[1],s[0]);
	return 0;
}
