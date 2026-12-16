#include <cstdio>
int n,r;
int main(){
	scanf("%d%d",&n,&r);
	if(n<10)
		r+=100*(10-n);
	printf("%d",r);
	return 0;
}
