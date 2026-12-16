#include<cstdio>
int n,m,r,c,a,b,R,C;
int main(){
	scanf("%d%d%d",&R,&C,&n);
	while(n--){
		scanf("%d%d%d",&r,&c,&a);
		if(r+c&1){
			if(a!=b)printf("No\n"),exit(0);
		}
		else{
			b=a;
			R=r;C=c;
		}
	}
	puts("Yes");
	return 0;
}
