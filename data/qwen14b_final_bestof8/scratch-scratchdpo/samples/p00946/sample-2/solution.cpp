#include<cstdio>
using namespace std;
int n,m,a[200005],b[200005];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)a[i]=i;
	while(m--){
		int x;
		scanf("%d",&x);
		if(a[x]!=x){
			b[a[x]]=a[x-1];
			a[x-1]=a[x];
			a[x]=x;
		}
	}
	for(int i=a[n];i;i=b[i])printf("%d\n",i);
	return 0;
}
