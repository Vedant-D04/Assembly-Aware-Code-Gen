#include <cstdio>

int main(){
	int n;
	scanf("%d",&n);
	int max = -1;
	int total = 0;
	for(int i=0;i<n;i++){
		int price;
		scanf("%d",&price);
		total+=price;
		if(price>max){
			max = price;
		}
	}
	printf("%d",total-max/2);
	return 0;
}
