#include <cstdio>
int n,x,y=0,z;
main(){
	scanf("%d",&n);
	while(n--){
		scanf("%d",&x);
		if(x>y){
			z+=y/2;
			y=x;
		}
		else z+=x;
	}
	printf("%d",z+y/2);
}
