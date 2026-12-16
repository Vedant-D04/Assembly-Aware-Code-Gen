#include<cstdio>
using namespace std;
char s[15],t[15],u[15];
int a,b;
int main(){
	scanf("%s %s",s,t);
	scanf("%d %d",&a,&b);
	scanf("%s",u);
	if(s==u)a--;
	else b--;
	printf("%d %d",a,b);
}
