#include<cstdio>
char s[11],t[11],u[11];int a,b;
main(){
	scanf("%s%s%d%d%s",s,t,&a,&b,u);
	if(!strcmp(s,u))a--;
	else b--;
	printf("%d %d",a,b);
}
