#include<cstdio>
using namespace std;
int t,n,m,a[110],b[110],sa,sb,c,d,ok;
int main(){
	while(scanf("%d%d",&n,&m)!=EOF){
		if(!n&&!m)break;
		sa=sb=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			sa+=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
			sb+=b[i];
		}
		c=d=0x3f3f3f3f;
		ok=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=m;j++)
				if(sa-a[i]+b[j]==sb-b[j]+a[i]){
					if(a[i]+b[j]<c+d)c=a[i],d=b[j];
					ok=1;
				}
		if(ok)printf("%d %d\n",c,d);
		else printf("-1\n");
	}
	return 0;
}
