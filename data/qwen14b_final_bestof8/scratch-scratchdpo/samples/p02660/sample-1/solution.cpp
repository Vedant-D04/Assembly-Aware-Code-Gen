#include<cstdio>
int n,i,j,t;
int main(){
	scanf("%d",&n);
	for(i=2;i*i<=n;++i){
		t=0;j=i;
		while(n%j==0){t++;n/=j;}
		if(t)printf("1\n"),0;
	}
	if(n>1)puts("1");
	return 0;
}
