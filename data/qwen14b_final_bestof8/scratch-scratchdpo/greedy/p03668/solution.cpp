#include<cstdio>
int n,m,a,b,c,d;
int main(){
	scanf("%d",&n);
	while(n>1){
		scanf("%d%d",&a,&b);
		if(a==1||b==1) n--;
	}
	if(n&1) printf("Alice\n");
	else printf("Bob\n");
	return 0;
}
