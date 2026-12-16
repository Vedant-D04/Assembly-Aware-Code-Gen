#include<cstdio>
int n,a,b,c,d;
int main(){
	scanf("%d",&n);
	scanf("%d%d",&a,&b);
	c=b-a;
	for(d=2;d<n;d++){
		scanf("%d",&b);
		if(b<a){
			a=b;
			continue;
		}
		if(b-a>c)
			c=b-a;
	}
	printf("%d",c);
	return 0;
}
