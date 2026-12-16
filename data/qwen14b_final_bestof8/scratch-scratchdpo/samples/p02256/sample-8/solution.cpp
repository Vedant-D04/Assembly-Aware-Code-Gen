#include<cstdio>
int a,b,t;
int main(){
	scanf("%d%d",&a,&b);
	while(a*b!=0){
		if(a>b){t=a;a=b;b=t;}
		a=a%b;
	}
	if(a==0)printf("%d\n",b);
	else printf("%d\n",a);
	return 0;
}
