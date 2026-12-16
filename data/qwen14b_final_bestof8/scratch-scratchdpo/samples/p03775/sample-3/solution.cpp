#include<cstdio>
int n,x,i;
int main(){
	scanf("%d",&n);
	for(x=1;x<=n;x*=10);
	for(;x>x/10;x/=10)
		for(i=x/10;i<=x;i*=10)
			if(n%i==0){
				printf("%d",i<n/i?i:n/i);
				return 0;
			}
}
