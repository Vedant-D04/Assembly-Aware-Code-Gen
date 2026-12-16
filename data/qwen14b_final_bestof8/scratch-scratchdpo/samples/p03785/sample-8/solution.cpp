#include<cstdio>
int n,C,K,i,a,t,b;
int main(){
	scanf("%d%d%d",&n,&C,&K);
	while(n--){
		scanf("%d",&a);
		b=(a+t+K-1)/K*K;
		t=b-(C-1);
	}
	return !printf("%d",t/C+(t%C!=0));
}
