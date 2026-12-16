#include<cstdio>
typedef long long ll;
ll k,a,b,c,d,e,f,g,h,i,j,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z;
int main(){
	scanf("%lld%lld%lld",&k,&a,&b);
	if(a>=b){
		printf("%lld",k+1);
		return 0;
	}
	x=k/a;
	y=k-x*a;
	z=x*b+y;
	printf("%lld",z);
	return 0;
}
