#include <cstdio>
char s[20];
int main(){
	scanf("%s",s);
	for(int i=0;i<19;++i)
		if(s[i]==',') putchar(' ');
		else putchar(s[i]);
	return 0;
}
