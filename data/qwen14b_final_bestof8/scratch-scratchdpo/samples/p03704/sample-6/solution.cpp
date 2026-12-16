#include<cstdio>
int d,n,m,a;
int main(){
	for(scanf("%d",&d),m=10;m<=d*2;m*=10)
		for(a=0;a<m/10;++a){
			n=a*m+d;
			if(n>=m&&n%10!=0&&n==a+rev(n/m))
				++a;
		}
	printf("%d",a);
	return 0;
}
