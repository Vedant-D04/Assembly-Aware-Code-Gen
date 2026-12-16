#include<cstdio>
const int maxn=1e9+5;
int n,m,a[maxn];
bool b[maxn];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d%d",&a[i],&m);
		if(a[i]==0){
			if(!b[m]){
				b[m]=1;
				printf("%d\n",++m);
			}
			else printf("%d\n",m);
		}
		else if(a[i]==1) printf("%d\n",b[m]);
	}
	return 0;
}
