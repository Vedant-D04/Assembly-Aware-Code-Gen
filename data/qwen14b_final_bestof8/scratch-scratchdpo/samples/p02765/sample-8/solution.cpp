#include<cstdio>
int n,r;
main(){
	scanf("%d%d",&n,&r);
	if(n<10)printf("%d\n",r+100*(10-n));
	else printf("%d\n",r);
}
