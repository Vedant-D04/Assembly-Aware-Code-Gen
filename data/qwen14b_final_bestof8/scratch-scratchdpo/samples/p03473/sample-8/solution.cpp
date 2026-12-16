#include <cstdio>
int main(){
	int m;
	scanf("%d",&m);
	if(m<=12){
		printf("%d",12-m);
	}else{
		printf("%d",36-m);
	}
	return 0;
}
