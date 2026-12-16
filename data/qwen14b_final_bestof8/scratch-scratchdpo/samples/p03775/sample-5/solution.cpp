#include <cstdio>
int main(){
	int n,a,b;
	scanf("%d",&n);
	for(a=1000000000;a>=1;a--){
		if(n%a==0){
			b=n/a;
			break;
		}
	}
	if(b<10) printf("1");
	else if(b<100) printf("2");
	else if(b<1000) printf("3");
	else if(b<10000) printf("4");
	else if(b<100000) printf("5");
	else if(b<1000000) printf("6");
	else if(b<10000000) printf("7");
	else if(b<100000000) printf("8");
	else if(b<1000000000) printf("9");
	else printf("10");
	return 0;
}
