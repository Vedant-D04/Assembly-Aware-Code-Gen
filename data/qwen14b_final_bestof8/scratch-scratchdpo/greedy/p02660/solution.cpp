#include<cstdio>
int n,m;
int main(){
	scanf("%d",&n);
	for(int i=2;i*i<=n;i++){
		if(n%i==0){
			m++;
			while(n%i==0)n/=i;
		}
	}
	if(n>1)m++;
	printf("%d",m);
	return 0;
}
