#include <stdio.h>
#include <algorithm>

int main(){
	char s[11], t[11], u[11];
	int a, b;
	scanf("%s %s", s, t);
	scanf("%d %d", &a, &b);
	scanf("%s", u);
	if(strcmp(s,u)==0) a--;
	else b--;
	printf("%d %d", a, b);
}
