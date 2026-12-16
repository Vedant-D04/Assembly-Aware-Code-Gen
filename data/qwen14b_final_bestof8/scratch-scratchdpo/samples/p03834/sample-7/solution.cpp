#include <cstdio>
char s[20];
int main(){
	for(int i=0;i<19;i++){
		s[i]=getchar();
		if(s[i]==',') putchar(' ');
		else putchar(s[i]);
	}
}
