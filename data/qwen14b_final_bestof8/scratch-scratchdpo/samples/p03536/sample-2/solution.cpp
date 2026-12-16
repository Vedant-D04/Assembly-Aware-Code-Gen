#include <cstdio>
using namespace std;
typedef long long ll;
ll n,h,p,a[5005],b[5005],c[5005];
int main(){
	scanf("%lld",&n);
	for(ll i=0;i<n;i++){
		scanf("%lld%lld",&h,&p);
		a[i]=h-p;
		b[i]=h;
		c[i]=p;
	}
	ll s=0,t=0,x=0,y=0;
	for(ll i=0;i<n;i++){
		x+=a[i];
		y+=b[i];
		if(x<=y) t++;
		else{
			ll u=0,v=0,w=0;
			for(ll j=0;j<n;j++){
				u+=c[j];
				v+=b[j];
				w+=a[j];
				if(u>v){
					printf("%lld",t);
					return 0;
				}
			}
			printf("%lld",t);
			return 0;
		}
	}
	printf("%lld",n);
	return 0;
}
