#include<cstdio>
int n,i,j,tot,x,y,z,a,b,c,p,q,r,s;
long long ans;
int main(){
	scanf("%d",&n);
	for (i=1;i<=n;i++){
		scanf("%d%d%d",&x,&y,&z);
		if (x<y){
			a++;
			p+=x;
			q+=y;
			r+=z;
		}
		if (y<z){
			b++;
			s+=y;
			tot+=z;
		}
	}
	ans=(long long)a*b*tot;
	for (i=1;i<=n;i++){
		scanf("%d%d%d",&x,&y,&z);
		if (x<y){
			c++;
			if (x>p) ans-=b*(tot-z);
			else if (y>q) ans-=b*(tot-r);
			else ans-=b*(tot-s);
		}
		if (y<z){
			if (y>s) ans-=a*(tot-z);
			else ans-=a*(tot-tot);
		}
	}
	printf("%lld",ans);
	return 0;
}
