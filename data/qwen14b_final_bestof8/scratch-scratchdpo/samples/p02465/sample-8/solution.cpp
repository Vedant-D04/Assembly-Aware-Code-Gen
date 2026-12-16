#include<cstdio>
int n,m,a,b;
int main(){
	scanf("%d",&n);
	while(n--){
		scanf("%d",&a);
		scanf("%d",&m);
		while(m-- && a>=b)scanf("%d",&b);
		if(a>b)printf("%d\n",a);
	}
	return 0;
}
