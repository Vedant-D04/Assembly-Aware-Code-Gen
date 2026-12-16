#include <cstdio>
using namespace std;
char s[10],t[10],u[10];
int a,b;
int main(){
	scanf("%s%s",s,t);
	scanf("%d%d",&a,&b);
	scanf("%s",u);
	if(!strcmp(s,u)) a--;
	else b--;
	printf("%d %d\n",a,b);
}
