#include<cstdio>
#include<algorithm>
using namespace std;
int n,a,b,q,x[1001],y[1001],z[1001],f[1000000001],l[1000000001];
char c[1001];
int main(){
	scanf("%d%d%d%d",&n,&a,&b,&q);
	for(int i=1;i<=a;i++)scanf("%d %c",&x[i],&c[i]);
	for(int i=1;i<=b;i++)scanf("%d %d",&y[i],&h[i]);
	for(int i=1;i<=q;i++)scanf("%d",&z[i]);
	for(int i=1;i<=a;i++)f[x[i]]=c[i]-'A';
	for(int i=1;i<=b;i++){
		if(!h[i])continue;
		int len=y[i]-h[i];
		for(int j=0;j<len;j++){
			if(f[y[i]+j]&&f[h[i]+j]&&f[y[i]+j]!=f[h[i]+j])return puts(""),0;
			f[y[i]+j]=f[h[i]+j];
		}
	}
	for(int i=1;i<=q;i++)printf("%c",f[z[i]]?'A'+f[z[i]]:'?');
	return 0;
}
