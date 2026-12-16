#include <cstdio>
int main(){
	int n;
	while((scanf("%d",&n)&&n){
		int i=1,j=1;
		while(i*i*i+j*j*(j+1)*(j+2)/6>n)i++;
		i--;
		while(i*i*i+j*j*(j+1)*(j+2)/6>n)j++;
		j--;
		printf("%d\n",i*i*i+j*j*(j+1)*(j+2)/6);
	}
	return 0;
}
