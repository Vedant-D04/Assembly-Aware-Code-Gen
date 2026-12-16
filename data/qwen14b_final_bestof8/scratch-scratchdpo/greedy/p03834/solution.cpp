#include <cstdio>
int main(){
	char s[20];
	scanf("%s",s);
	for(int i=0;i<19;i++){
		if(s[i]==',') putchar(' ');
		else putchar(s[i]);
	}
	return 0;
}
