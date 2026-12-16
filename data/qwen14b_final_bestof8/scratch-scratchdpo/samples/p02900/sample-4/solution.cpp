#include<cstdio>
int a,b,x,y,tot=0;
int main(){
	scanf("%d%d",&a,&b);
	x=__gcd(a,b);
	while(x){
		tot++;
		y=x;
		for(int i=2;i*i<=x;i++)
			if(x%i==0)
				while(x%i==0)x/=i;
		if(y>x)tot--;
	}
	printf("%d",tot);
	return 0;
}
