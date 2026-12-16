#include<cstdio>
using namespace std;
typedef long long ll;
ll n,a,b,c,d,e,f,g,h,i,j,k,l,m,o,p,q,r,s,t,u,v,w,x,y,z;
int main(){
	scanf("%lld",&n);
	if(n==1){printf("0");return 0;}
	for(i=2;;i++){
		if(n%i==0){break;}
	}
	a=i;
	b=1;
	while(n%a==0){
		n/=a;
		b++;
	}
	c=0;
	for(i=2;;i++){
		if(n%i==0){c++;break;}
	}
	if(c==0){printf("1");return 0;}
	d=i;
	e=1;
	while(n%d==0){
		n/=d;
		e++;
	}
	f=0;
	for(i=2;;i++){
		if(n%i==0){f++;break;}
	}
	if(f==0){printf("2");return 0;}
	g=i;
	h=1;
	while(n%g==0){
		n/=g;
		h++;
	}
	i=0;
	if(b>=2){i++;}
	if(e>=2){i++;}
	if(h>=2){i++;}
	printf("%lld",i);
	return 0;
}
