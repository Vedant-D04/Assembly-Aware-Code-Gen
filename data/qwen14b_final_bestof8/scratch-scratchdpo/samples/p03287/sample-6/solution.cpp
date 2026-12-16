#include<cstdio>
int n,m,a[100005],b[1000005],s=0,c=1;
int main(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++){
		scanf("%d",&a[i]);
		s=(s+a[i])%m;
		b[s]++;
	}
	for(int i=0;i<m;i++)
		c+=b[i]*(b[i]-1)/2;
	printf("%d",c);
}
