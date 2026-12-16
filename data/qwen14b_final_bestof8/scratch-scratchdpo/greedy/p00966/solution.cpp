#include<cstdio>
int n,a,b,q,x[1001],y[1001],h[1001],z[1001],f[1000000001];
char c[1001];
int main(){
	scanf("%d%d%d%d",&n,&a,&b,&q);
	for(int i=1;i<=a;i++)scanf("%d %c",&x[i],&c[i]);
	for(int i=1;i<=b;i++)scanf("%d%d",&y[i],&h[i]);
	for(int i=1;i<=q;i++)scanf("%d",&z[i]);
	for(int i=1;i<=a;i++)f[x[i]]=c[i]-'A'+1;
	for(int i=b;i>=1;i--){
		if(h[i])for(int j=y[i];j<=n;j++){
			if(f[j]&&f[j+y[i]-y[i-h[i]]]!=f[j])f[j]=0;
			else if(!f[j])f[j]=f[j+y[i]-y[i-h[i]]];
		}
	}
	for(int i=1;i<=q;i++)printf("%c",f[z[i]]?'A'+f[z[i]]-1:'?');
	return 0;
}
