#include<cstdio>
int n,x,y,a,b;
char s[10];
main(){
	scanf("%d",&n);
	while(n-->1){
		scanf("%d%d",&x,&y);
		a+=(x==1);
		b+=(y==1);
	}
	if(a&&b)puts("Alice");
	else puts(a?"Bob":"Alice");
}
