#include<cstdio>
int n,m,i,j,k,l,t,a[100005],b[100005];
char s[100005],t[100005];
int main(){
	scanf("%d%d%s%s",&n,&m,s+1,t+1);
	for(i=1;i<=n;++i)a[i]=a[i-1]+(s[i]==s[i-n]);
	for(i=1;i<=m;++i)b[i]=b[i-1]+(t[i]==t[i-m]);
	for(i=n*m;i>=1;--i)if((i%n==0)&&(i%m==0)){
		l=i/n;k=i/m;
		t=1;
		for(j=1;j<=n;++j)if(a[j*l]!=a[(j-1)*l])t=0;
		for(j=1;j<=m;++j)if(b[j*k]!=b[(j-1)*k])t=0;
		if(t){printf("%d",i);return 0;}
	}
	printf("-1");
	return 0;
}
