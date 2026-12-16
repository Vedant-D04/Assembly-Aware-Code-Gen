#include<cstdio>
int a,b,x;
int main(){
	scanf("%d%d",&a,&b);
	for(x=2;x<=a&&x<=b;x++){
		if(a%x==0&&b%x==0){
			a/=x; b/=x;
			x--;
		}
	}
	printf("%d\n",a+b-1);
	return 0;
}
