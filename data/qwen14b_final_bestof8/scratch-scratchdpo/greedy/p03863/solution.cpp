#include<cstdio>
int main(){
	int n;
	char c;
	scanf("%d%c",&n,&c);
	while(--n){
		char t;
		scanf("%c",&t);
		if(t==c){
			printf("Second\n");
			return 0;
		}
		c=t;
	}
	printf("First\n");
	return 0;
}
