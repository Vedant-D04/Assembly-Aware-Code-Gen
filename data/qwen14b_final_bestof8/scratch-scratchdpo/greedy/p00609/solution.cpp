#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,r,x,y,a[100001],b[100001];
int main(){
	while(scanf("%d%d%d",&n,&m,&r)!=EOF){
		if(n==0&&m==0)break;
		for(int i=1;i<=n;i++)scanf("%d%d",&a[i],&b[i]);
		for(int i=1;i<=m;i++){
			scanf("%d%d",&x,&y);
			int t=0;
			for(int j=1;j<=n;j++)
				if((a[j]-x)*(a[j]-x)+(b[j]-y)*(b[j]-y)<=4*r*r)t++;
			printf("%d\n",t);
		}
	}
	return 0;
}
