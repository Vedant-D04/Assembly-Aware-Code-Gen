#include<cstdio>
int main(){
	int n,m,x,a[200001],b[100001];
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)a[i]=i;
	for(int i=1;i<=m;i++){
		scanf("%d",&x);
		b[i]=x;
	}
	for(int i=m;i>=1;i--){
		x=b[i];
		for(int j=a[x];j<n;j++)a[j]=a[j+1];
		a[n]=x;
	}
	for(int i=n;i>=1;i--)printf("%d\n",a[i]);
	return 0;
}
