#include<cstdio>
#define rep(i,n) for(int i=0;i<(n);i++)
typedef long long ll;
int n,a[100010],b[100010];
int main(){
	scanf("%d",&n);
	rep(i,n)scanf("%d",a+i);
	ll ans=0;
	rep(i,n){
		int x=b[0]=a[i],y=1,z=0;
		rep(j,i+1,n){
			if(a[j]<x)x=a[j],z++;
			else if(a[j]>x)y++,z=0;
			if(y==z+1)ans+=a[j],x=a[j],y=z=0;
			b[y+z]=a[j];
		}
		ans+=x;
	}
	printf("%lld\n",ans/(n*(n+1)/2));
	return 0;
}
