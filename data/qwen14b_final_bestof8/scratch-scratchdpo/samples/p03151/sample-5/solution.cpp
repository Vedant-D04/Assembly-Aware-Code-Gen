#include<cstdio>
int n,a,b,c,d;
int main(){
	scanf("%d",&n);
	while(n--){
		scanf("%d%d",&a,&b);
		c+=a;b-=a;d+=b;
	}
	if(c<d||c<0)puts("-1");
	else printf("%d\n",c-d);
}
